#include <linux/export.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/string.h>
#include <xiaomi-msm8953/mach.h>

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

#if (IS_ENABLED(CONFIG_MACH_XIAOMI_MIDO) || \
	IS_ENABLED(CONFIG_MACH_XIAOMI_VINCE)) && \
	IS_ENABLED(CONFIG_FINGERPRINT_FPC1020)
extern int xiaomi_msm8953_fingerprint_fpc_mido_init(void);
#endif
#if IS_ENABLED(CONFIG_MACH_XIAOMI_ROSY) && \
	IS_ENABLED(CONFIG_FINGERPRINT_FPC1020_ROSY)
extern int xiaomi_msm8953_fingerprint_fpc_rosy_init(void);
#endif
#if IS_ENABLED(CONFIG_MACH_XIAOMI_YSL) && IS_ENABLED(CONFIG_FINGERPRINT_FPC)
extern int xiaomi_msm8953_fingerprint_fpc_ysl_init(void);
#endif
#if IS_ENABLED(CONFIG_MACH_XIAOMI_MIDO) && \
	IS_ENABLED(CONFIG_FINGERPRINT_GOODIX_GF3208)
extern int xiaomi_msm8953_fingerprint_goodix_mido_init(void);
#endif
#if IS_ENABLED(CONFIG_MACH_XIAOMI_ROSY) && \
	IS_ENABLED(CONFIG_FINGERPRINT_GF3208_ROSY)
extern int xiaomi_msm8953_fingerprint_goodix_rosy_init(void);
#endif
#if IS_ENABLED(CONFIG_MACH_XIAOMI_VINCE) && \
	IS_ENABLED(CONFIG_FINGERPRINT_GOODIX_GF3208_VINCE)
extern int xiaomi_msm8953_fingerprint_goodix_vince_init(void);
#endif
#if IS_ENABLED(CONFIG_MACH_XIAOMI_YSL) && \
	IS_ENABLED(CONFIG_GOODIX_FINGERPRINT)
extern int xiaomi_msm8953_fingerprint_goodix_ysl_init(void);
#endif

static int __init xiaomi_msm8953_fingerprint_init(void)
{
#if IS_ENABLED(CONFIG_MACH_XIAOMI_YSL) || \
	((IS_ENABLED(CONFIG_MACH_XIAOMI_MIDO) || \
	  IS_ENABLED(CONFIG_MACH_XIAOMI_VINCE)) && \
	 IS_ENABLED(CONFIG_FINGERPRINT_FPC1020)) || \
	(IS_ENABLED(CONFIG_MACH_XIAOMI_MIDO) && \
	 IS_ENABLED(CONFIG_FINGERPRINT_GOODIX_GF3208)) || \
	(IS_ENABLED(CONFIG_MACH_XIAOMI_ROSY) && \
	 (IS_ENABLED(CONFIG_FINGERPRINT_FPC1020_ROSY) || \
	  IS_ENABLED(CONFIG_FINGERPRINT_GF3208_ROSY))) || \
	(IS_ENABLED(CONFIG_MACH_XIAOMI_VINCE) && \
	 IS_ENABLED(CONFIG_FINGERPRINT_GOODIX_GF3208_VINCE))
	enum xiaomi_msm8953_mach_types mach = xiaomi_msm8953_mach_get();
#endif

#if IS_ENABLED(CONFIG_MACH_XIAOMI_YSL)
	if (mach == XIAOMI_MSM8953_MACH_YSL) {
		switch (xiaomi_ysl_fpsensor_variant) {
			case XIAOMI_YSL_FPSENSOR_FPC:
#if IS_ENABLED(CONFIG_FINGERPRINT_FPC)
				xiaomi_msm8953_fingerprint_fpc_ysl_init();
#endif
				return 0;
			case XIAOMI_YSL_FPSENSOR_GOODIX:
#if IS_ENABLED(CONFIG_GOODIX_FINGERPRINT)
				xiaomi_msm8953_fingerprint_goodix_ysl_init();
#endif
				return 0;
			default:
#if IS_ENABLED(CONFIG_FINGERPRINT_FPC)
				xiaomi_msm8953_fingerprint_fpc_ysl_init();
#endif
#if IS_ENABLED(CONFIG_GOODIX_FINGERPRINT)
				xiaomi_msm8953_fingerprint_goodix_ysl_init();
#endif
				return 0;
		}
	}
#endif

#if (IS_ENABLED(CONFIG_MACH_XIAOMI_MIDO) || \
	IS_ENABLED(CONFIG_MACH_XIAOMI_VINCE)) && \
	IS_ENABLED(CONFIG_FINGERPRINT_FPC1020)
	if (mach == XIAOMI_MSM8953_MACH_VINCE ||
		mach == XIAOMI_MSM8953_MACH_MIDO)
		xiaomi_msm8953_fingerprint_fpc_mido_init();
#endif

#if IS_ENABLED(CONFIG_MACH_XIAOMI_ROSY) && \
	IS_ENABLED(CONFIG_FINGERPRINT_FPC1020_ROSY)
	if (mach == XIAOMI_MSM8953_MACH_ROSY)
		xiaomi_msm8953_fingerprint_fpc_rosy_init();
#endif

#if IS_ENABLED(CONFIG_MACH_XIAOMI_MIDO) && \
	IS_ENABLED(CONFIG_FINGERPRINT_GOODIX_GF3208)
	if (mach == XIAOMI_MSM8953_MACH_MIDO)
		xiaomi_msm8953_fingerprint_goodix_mido_init();
#endif

#if IS_ENABLED(CONFIG_MACH_XIAOMI_ROSY) && \
	IS_ENABLED(CONFIG_FINGERPRINT_GF3208_ROSY)
	if (mach == XIAOMI_MSM8953_MACH_ROSY)
		xiaomi_msm8953_fingerprint_goodix_rosy_init();
#endif

#if IS_ENABLED(CONFIG_MACH_XIAOMI_VINCE) && \
	IS_ENABLED(CONFIG_FINGERPRINT_GOODIX_GF3208_VINCE)
	if (mach == XIAOMI_MSM8953_MACH_VINCE)
		xiaomi_msm8953_fingerprint_goodix_vince_init();
#endif

	return 0;
}
module_init(xiaomi_msm8953_fingerprint_init);
