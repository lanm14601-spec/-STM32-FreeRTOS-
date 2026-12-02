#ifndef APP_WATCHDOG_H
#define APP_WATCHDOG_H
#include "FreeRTOS.h"
#include "task.h"
#include "watchdog_health.h"
void App_Watchdog_CaptureResetFlags(void);
/* Call once, LAST, before scheduler. 1=config, 2=duplicate, 3=task,
 * 4=LSI timeout, 5=IWDG update timeout. Watchdog stays enabled until reset. */
int App_Watchdog_Start(void);
/* Task context only; report completed work or a completed idle wait. */
void App_Watchdog_Report(WatchdogTask task);
extern volatile uint32_t g_watchdog_reset_flags;
extern volatile uint32_t g_watchdog_iwdg_reset;
extern volatile uint32_t g_watchdog_enabled;
extern volatile uint32_t g_watchdog_feed_count;
extern volatile uint32_t g_watchdog_seen_mask;
extern volatile uint32_t g_watchdog_fault_mask;
/* 0=not started, 1=startup, 2=healthy, 3=fault latched */
extern volatile uint32_t g_watchdog_state;
extern volatile UBaseType_t g_watchdog_stack_free;
/* Test only: suppress selected heartbeats. BSS resets it to zero on reboot. */
extern volatile uint32_t g_watchdog_test_ignore_mask;
#endif
