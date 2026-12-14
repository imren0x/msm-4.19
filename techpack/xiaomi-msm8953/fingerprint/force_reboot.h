#ifndef __FINGERPRINT_FORCE_REBOOT_MI8953_H
#define __FINGERPRINT_FORCE_REBOOT_MI8953_H

#include <linux/types.h>

#if IS_ENABLED(CONFIG_FINGERPRINT_FORCE_REBOOT_MI8953)
void xiaomi_msm8953_fingerprint_force_reboot_press(bool pressed);
#else
static inline void
xiaomi_msm8953_fingerprint_force_reboot_press(bool pressed)
{
}
#endif

#endif
