#include "bsp_watchdog.h"
#include "watchdog_config.h"
/* STM32F103 register addresses from RM0008; no additional library .c needed. */
#define WDG_REG(address) (*(volatile uint32_t *)(address))
#define WDG_RCC_CSR WDG_REG(0x40021024UL)
#define WDG_DBG_CR  WDG_REG(0xE0042004UL)
#define WDG_KR      WDG_REG(0x40003000UL)
#define WDG_PR      WDG_REG(0x40003004UL)
#define WDG_RLR     WDG_REG(0x40003008UL)
#define WDG_SR      WDG_REG(0x4000300CUL)
uint32_t BSP_Watchdog_CaptureResetFlags(void)
{
    uint32_t flags = WDG_RCC_CSR & 0xFE000000UL;
    WDG_RCC_CSR |= 1UL << 24; /* RMVF: clear flags AFTER capture. */
    return flags;
}
int BSP_Watchdog_Start(void)
{
    uint32_t remaining = WDG_REGISTER_WAIT_LIMIT;
#if WDG_FREEZE_ON_DEBUG_HALT
    WDG_DBG_CR |= 1UL << 8;
#else
    WDG_DBG_CR &= ~(1UL << 8);
#endif
    WDG_RCC_CSR |= 1UL; /* LSION */
    while ((WDG_RCC_CSR & 2UL) == 0U)
        if (--remaining == 0U) return 1;
    remaining = WDG_REGISTER_WAIT_LIMIT;
    while ((WDG_SR & 3UL) != 0U)
        if (--remaining == 0U) return 2;
    WDG_KR = 0x5555UL;
    WDG_PR = 4UL; /* divide by 64 */
    WDG_RLR = WDG_RELOAD;
    remaining = WDG_REGISTER_WAIT_LIMIT;
    while ((WDG_SR & 3UL) != 0U)
        if (--remaining == 0U) return 2;
    WDG_KR = 0xAAAAUL;
    WDG_KR = 0xCCCCUL;
    return 0;
}
void BSP_Watchdog_Feed(void) { WDG_KR = 0xAAAAUL; }
