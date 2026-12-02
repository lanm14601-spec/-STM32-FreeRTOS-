#ifndef WATCHDOG_HEALTH_H
#define WATCHDOG_HEALTH_H
#include <stdint.h>
typedef enum { WDG_TASK_ADC = 0, WDG_TASK_DHT, WDG_TASK_KEY,
               WDG_TASK_DISPLAY, WDG_TASK_CONSOLE, WDG_TASK_MONITOR,
               WDG_TASK_COUNT } WatchdogTask;
#define WDG_ALL_MASK ((1UL << WDG_TASK_COUNT) - 1UL)
typedef struct {
    uint32_t last[WDG_TASK_COUNT];
    uint32_t seen_mask;
    uint32_t fault_mask;
    uint32_t start;
    uint8_t startup_done;
} WatchdogHealth;
extern const uint32_t g_watchdog_budget_ms[WDG_TASK_COUNT];
void WatchdogHealth_Init(WatchdogHealth *h, uint32_t now);
void WatchdogHealth_Report(WatchdogHealth *h, WatchdogTask task, uint32_t now);
/* Faults latch until Init. Returns nonzero only when feeding is permitted. */
uint8_t WatchdogHealth_Check(WatchdogHealth *h, uint32_t now);
#endif
