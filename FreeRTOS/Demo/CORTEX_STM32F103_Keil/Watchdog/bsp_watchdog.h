#ifndef BSP_WATCHDOG_H
#define BSP_WATCHDOG_H
#include <stdint.h>
#define BSP_WDG_RESET_FLAG (1UL << 29)
uint32_t BSP_Watchdog_CaptureResetFlags(void);
/* Software-start watchdog option assumed. Returns 1=LSI, 2=update timeout. */
int BSP_Watchdog_Start(void);
void BSP_Watchdog_Feed(void);
#endif
