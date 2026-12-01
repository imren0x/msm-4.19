/*
 * netlink interface
 *
 * Copyright (c) 2017 Goodix
 * Copyright (C) 2019 XiaoMi, Inc.
 */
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

static u32 rosy_pid;
static struct sock *rosy_nl_sk;

int rosy_sendnlmsg(u8 message)
{
	struct sk_buff *skb;
	struct nlmsghdr *nlh;
	int ret;

	if (!rosy_nl_sk || !rosy_pid)
		return -ENODEV;

	skb = alloc_skb(NLMSG_SPACE(MAX_MSGSIZE), GFP_ATOMIC);
	if (!skb)
		return -ENOMEM;

	nlh = nlmsg_put(skb, 0, 0, 0, MAX_MSGSIZE, 0);
	if (!nlh) {
		kfree_skb(skb);
		return -EMSGSIZE;
	}

	NETLINK_CB(skb).portid = 0;
	NETLINK_CB(skb).dst_group = 0;

	memset(NLMSG_DATA(nlh), 0, MAX_MSGSIZE);
	((u8 *)NLMSG_DATA(nlh))[0] = message;

	ret = netlink_unicast(rosy_nl_sk, skb, rosy_pid, MSG_DONTWAIT);
	if (ret > 0)
		ret = 0;

	return ret;
}

static void rosy_nl_data_ready(struct sk_buff *__skb)
{
	struct sk_buff *skb;
	struct nlmsghdr *nlh;

	skb = skb_get(__skb);
	if (skb->len >= NLMSG_HDRLEN) {
		nlh = nlmsg_hdr(skb);
		if (nlh->nlmsg_len >= NLMSG_HDRLEN &&
		    nlh->nlmsg_len <= skb->len) {
			rosy_pid = nlh->nlmsg_pid;
		}
	}
	kfree_skb(skb);
}

int rosy_netlink_init(void)
{
    struct netlink_kernel_cfg netlink_cfg;

    memset(&netlink_cfg, 0, sizeof(struct netlink_kernel_cfg));

    netlink_cfg.groups = 0;
    netlink_cfg.flags = 0;
    netlink_cfg.input = rosy_nl_data_ready;
    netlink_cfg.cb_mutex = NULL;

    rosy_nl_sk = netlink_kernel_create(&init_net, NETLINK_TEST,
            &netlink_cfg);

    if (!rosy_nl_sk) {
        pr_err("create netlink socket error\n");
        return 1;
    }

    return 0;
}

void rosy_netlink_exit(void)
{
    if (rosy_nl_sk != NULL) {
        netlink_kernel_release(rosy_nl_sk);
        rosy_nl_sk = NULL;
    }

    pr_info("self module exited\n");
}