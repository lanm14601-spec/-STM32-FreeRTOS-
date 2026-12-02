#include "app_watchdog.h"
#include "bsp_watchdog.h"
#include "watchdog_config.h"
static WatchdogHealth s_health;
static TaskHandle_t s_task = NULL;
volatile uint32_t g_watchdog_reset_flags = 0U;
volatile uint32_t g_watchdog_iwdg_reset = 0U;
volatile uint32_t g_watchdog_enabled = 0U;
volatile uint32_t g_watchdog_feed_count = 0U;
volatile uint32_t g_watchdog_seen_mask = 0U;
volatile uint32_t g_watchdog_fault_mask = 0U;
volatile uint32_t g_watchdog_state = 0U;
volatile UBaseType_t g_watchdog_stack_free = 0U;
volatile uint32_t g_watchdog_test_ignore_mask = 0U;
void App_Watchdog_CaptureResetFlags(void)
{
    g_watchdog_reset_flags = BSP_Watchdog_CaptureResetFlags();
    g_watchdog_iwdg_reset =
        (g_watchdog_reset_flags & BSP_WDG_RESET_FLAG) ? 1U : 0U;
}
void App_Watchdog_Report(WatchdogTask task)
{
    if ((unsigned int)task >= WDG_TASK_COUNT) return;
    taskENTER_CRITICAL();
    if ((g_watchdog_test_ignore_mask & (1UL << task)) == 0U)
        WatchdogHealth_Report(&s_health, task, (uint32_t)xTaskGetTickCount());
    taskEXIT_CRITICAL();
}
static void WatchdogTaskMain(void *parameter)
{
    uint8_t healthy;
    (void)parameter;
    for (;;)
    {
        taskENTER_CRITICAL();
        healthy = WatchdogHealth_Check(&s_health, (uint32_t)xTaskGetTickCount());
        g_watchdog_seen_mask = s_health.seen_mask;
        g_watchdog_fault_mask = s_health.fault_mask;
        g_watchdog_state = !healthy ? 3U : (s_health.startup_done ? 2U : 1U);
        taskEXIT_CRITICAL();
        if (healthy != 0U)
        {
            BSP_Watchdog_Feed();
            ++g_watchdog_feed_count;
        }
        g_watchdog_stack_free = uxTaskGetStackHighWaterMark(NULL);
        vTaskDelay(pdMS_TO_TICKS(WDG_CHECK_MS));
    }
}
int App_Watchdog_Start(void)
{
    int result;
    if ((configTICK_RATE_HZ != 1000) || (configUSE_16_BIT_TICKS != 0) ||
        (configMAX_PRIORITIES < 5)) return 1;
    if (s_task != NULL) return 2;
    WatchdogHealth_Init(&s_health, (uint32_t)xTaskGetTickCount());
    if (xTaskCreate(WatchdogTaskMain, "Watchdog", 192, NULL, 4, &s_task) != pdPASS)
        return 3;
    result = BSP_Watchdog_Start();
    if (result != 0)
    {
        vTaskDelete(s_task);
        s_task = NULL;
        return result + 3;
    }
    g_watchdog_enabled = 1U;
    g_watchdog_state = 1U;
    return 0;
}
