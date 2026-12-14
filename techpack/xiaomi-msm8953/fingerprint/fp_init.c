#include <linux/export.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/string.h>
#include <linux/delay.h>
#include <linux/reboot.h>
#include <linux/workqueue.h>
#include <xiaomi-msm8953/mach.h>
#include "force_reboot.h"

#if IS_ENABLED(CONFIG_FINGERPRINT_FORCE_REBOOT_MI8953)
#define FP_FORCE_REBOOT_DELAY_MS	10000

static struct delayed_work fp_force_reboot_work;

static void fp_force_reboot(struct work_struct *work)
{
	pr_warn("Fingerprint held for 10 seconds: forcing reboot\n");
	kernel_restart("fingerprint long press");
}

void xiaomi_msm8953_fingerprint_force_reboot_press(bool pressed)
{
	if (pressed)
		mod_delayed_work(system_wq, &fp_force_reboot_work,
				 msecs_to_jiffies(FP_FORCE_REBOOT_DELAY_MS));
	else
		cancel_delayed_work_sync(&fp_force_reboot_work);
}
EXPORT_SYMBOL(xiaomi_msm8953_fingerprint_force_reboot_press);
#endif

#if IS_ENABLED(CONFIG_MACH_XIAOMI_YSL)
enum xiaomi_ysl_fpsensor_variants {
	XIAOMI_YSL_FPSENSOR_UNKNOWN = 0,
	XIAOMI_YSL_FPSENSOR_FPC,
	XIAOMI_YSL_FPSENSOR_GOODIX,
};

static enum xiaomi_ysl_fpsensor_variants xiaomi_ysl_fpsensor_variant = XIAOMI_YSL_FPSENSOR_UNKNOWN;

static int __init xiaomi_ysl_fpsensor_setup(char *str)
{
	if (strcmp(str, "fpc") == 0)
		xiaomi_ysl_fpsensor_variant = XIAOMI_YSL_FPSENSOR_FPC;
	else if (strcmp(str, "goodix") == 0 || strcmp(str, "gdx") == 0)
		xiaomi_ysl_fpsensor_variant = XIAOMI_YSL_FPSENSOR_GOODIX;

	pr_info("%s: Xiaomi YSL fingerprint sensor variant: %s %d\n", __func__, str, xiaomi_ysl_fpsensor_variant);
	return 1;
}
__setup("androidboot.fpsensor=", xiaomi_ysl_fpsensor_setup);
#endif

extern int xiaomi_msm8953_fingerprint_fpc_mido_init(void);
extern int xiaomi_msm8953_fingerprint_fpc_ysl_init(void);
extern int xiaomi_msm8953_fingerprint_goodix_mido_init(void);
extern int xiaomi_msm8953_fingerprint_goodix_vince_init(void);
extern int xiaomi_msm8953_fingerprint_goodix_ysl_init(void);

static int __init xiaomi_msm8953_fingerprint_init(void)
{
	enum xiaomi_msm8953_mach_types mach = xiaomi_msm8953_mach_get();

#if IS_ENABLED(CONFIG_FINGERPRINT_FORCE_REBOOT_MI8953)
	INIT_DELAYED_WORK(&fp_force_reboot_work, fp_force_reboot);
#endif

#if IS_ENABLED(CONFIG_MACH_XIAOMI_YSL)
	if (mach == XIAOMI_MSM8953_MACH_YSL) {
		switch (xiaomi_ysl_fpsensor_variant) {
			case XIAOMI_YSL_FPSENSOR_FPC:
				xiaomi_msm8953_fingerprint_fpc_ysl_init();
				return 0;
			case XIAOMI_YSL_FPSENSOR_GOODIX:
				xiaomi_msm8953_fingerprint_goodix_ysl_init();
				return 0;
			default:
				xiaomi_msm8953_fingerprint_fpc_ysl_init();
				xiaomi_msm8953_fingerprint_goodix_ysl_init();
				return 0;
		}
	}
#endif
	
	if (mach == XIAOMI_MSM8953_MACH_VINCE ||
		mach == XIAOMI_MSM8953_MACH_MIDO)
		xiaomi_msm8953_fingerprint_fpc_mido_init();
	
	if (mach == XIAOMI_MSM8953_MACH_MIDO)
		xiaomi_msm8953_fingerprint_goodix_mido_init();
	
	if (mach == XIAOMI_MSM8953_MACH_VINCE)
		xiaomi_msm8953_fingerprint_goodix_vince_init();

	return 0;
}
module_init(xiaomi_msm8953_fingerprint_init);
