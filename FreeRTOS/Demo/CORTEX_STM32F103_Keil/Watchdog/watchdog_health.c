#include <string.h>
#include "watchdog_health.h"
#include "watchdog_config.h"
const uint32_t g_watchdog_budget_ms[WDG_TASK_COUNT] = {
    1000U, 4000U, 500U, 2000U, 1000U, 1500U
};
void WatchdogHealth_Init(WatchdogHealth *h, uint32_t now)
{
    memset(h, 0, sizeof(*h));
    h->start = now;
}
void WatchdogHealth_Report(WatchdogHealth *h, WatchdogTask task, uint32_t now)
{
    if ((unsigned int)task >= WDG_TASK_COUNT) return;
    h->last[task] = now;
    h->seen_mask |= 1UL << task;
}
uint8_t WatchdogHealth_Check(WatchdogHealth *h, uint32_t now)
{
    unsigned int i;
    uint32_t bit;
    if ((h->seen_mask == WDG_ALL_MASK) ||
        ((uint32_t)(now - h->start) >= WDG_STARTUP_GRACE_MS))
        h->startup_done = 1U;
    for (i = 0U; i < WDG_TASK_COUNT; ++i)
    {
        bit = 1UL << i;
        if ((h->seen_mask & bit) != 0U)
        {
            if ((uint32_t)(now - h->last[i]) >= g_watchdog_budget_ms[i])
                h->fault_mask |= bit;
        }
        else if (h->startup_done != 0U) h->fault_mask |= bit;
    }
    return (uint8_t)(h->fault_mask == 0U);
}
