#include <linux/init.h>
#include <linux/module.h>
#include <linux/timer.h>
#include <linux/time.h>
#include <linux/types.h>
#include <net/sock.h>
#include <net/netlink.h>
#include "gf_spi.h"

#define NETLINK_TEST 25
#define MAX_MSGSIZE 32

u32 vince_pid;
struct sock *vince_nl_sk = NULL;

struct gf_uk_channel {
    int channel_id;
    int reserved;
    char buf[3*1024];
    int len;
};

void vince_sendnlmsg(u8 message)
{
	struct sk_buff *skb;
	struct nlmsghdr *nlh;
	int ret;

	if (!vince_nl_sk || !vince_pid)
		return;

	skb = alloc_skb(NLMSG_SPACE(MAX_MSGSIZE), GFP_ATOMIC);
	if (!skb) {
		pr_debug_ratelimited("%s: event notification dropped\n",
				     __func__);
		return;
	}

	nlh = nlmsg_put(skb, 0, 0, 0, MAX_MSGSIZE, 0);
	if (!nlh) {
		kfree_skb(skb);
		return;
	}

	NETLINK_CB(skb).portid = 0;
	NETLINK_CB(skb).dst_group = 0;
	memset(NLMSG_DATA(nlh), 0, MAX_MSGSIZE);
	((u8 *)NLMSG_DATA(nlh))[0] = message;

	ret = netlink_unicast(vince_nl_sk, skb, vince_pid, MSG_DONTWAIT);
	if (ret < 0)
		pr_err("my_net_link: netlink send failed: %d\n", ret);
}

void vince_nl_data_ready(struct sk_buff *__skb)
{
	struct sk_buff *skb;
	struct nlmsghdr *nlh;
	char str[100] = { 0 };
	size_t payload_len, copy_len;

	skb = skb_get(__skb);
	if (skb->len >= NLMSG_HDRLEN) {
		nlh = nlmsg_hdr(skb);
		if (nlh->nlmsg_len >= NLMSG_HDRLEN &&
		    nlh->nlmsg_len <= skb->len) {
			payload_len = NLMSG_PAYLOAD(nlh, 0);
			copy_len = min_t(size_t, payload_len, sizeof(str) - 1);
			memcpy(str, NLMSG_DATA(nlh), copy_len);
			str[copy_len] = '\0';
			vince_pid = nlh->nlmsg_pid;
			if (vince_pid)
				pr_info("Message pid %u received:%s\n",
					vince_pid, str);
		}
	}
	kfree_skb(skb);
}

int vince_netlink_init(void)
{
    struct netlink_kernel_cfg netlink_cfg;
    memset(&netlink_cfg, 0, sizeof(struct netlink_kernel_cfg));

    netlink_cfg.groups = 0;
    netlink_cfg.flags = 0;
    netlink_cfg.input = vince_nl_data_ready;
    netlink_cfg.cb_mutex = NULL;

    vince_nl_sk = netlink_kernel_create(&init_net, NETLINK_TEST,
            &netlink_cfg);

    if (!vince_nl_sk) {
        printk(KERN_ERR "my_net_link: create netlink socket error.\n");
        return 1;
    }

    return 0;
}

void vince_netlink_exit(void)
{
    if (vince_nl_sk != NULL) {
        netlink_kernel_release(vince_nl_sk);
        vince_nl_sk = NULL;
    }

    printk("my_net_link: self module exited\n");
}