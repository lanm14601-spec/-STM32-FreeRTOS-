#ifndef WATCHDOG_CONFIG_H
#define WATCHDOG_CONFIG_H
#define WDG_CHECK_MS 100U
#define WDG_STARTUP_GRACE_MS 6000U
/* F103 LSI nominal 40 kHz: 64 * (2499 + 1) / 40000 = 4 s.
 * Actual timeout varies with LSI frequency. */
#define WDG_RELOAD 2499U
#define WDG_FREEZE_ON_DEBUG_HALT 1U
#define WDG_REGISTER_WAIT_LIMIT 2000000UL
#endif
