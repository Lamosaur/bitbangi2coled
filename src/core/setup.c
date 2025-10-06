#include "uartcontrol.h"
#include "ledcontrol.h"

#define PLL_CLOCK       192000000
#define NANO120CLOCK    42000000
#define SYSTICK_CLOCK_120 (uint32_t)NANO120CLOCK*0.05
#define SYSTICK_CLOCK_480 (uint32_t)PLL_CLOCK*0.05
uint32_t PLL_Freq;
uint32_t HCLK_Freq;
uint32_t CPU_Freq;

void HardFault_Handler()
{
    while(1)
    {
        __NOP();
    }
}

void ProcessHardFault(uint32_t lr, uint32_t msp, uint32_t psp)
{
   
}
void SH_Return(){
  return;
}
void SysTick_Handler(void)
{
    millis += 50;
    millis500 += 50;
}

#if PLATFORM == PLATFORM_NANO120SERIES
void SysTick_Init(void) 
  {
    SysTick->VAL = 0;
    SysTick->LOAD = SYSTICK_CLOCK_120;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | //set hclk as source 0.05 * 12000000 = 600000
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;
  }
#elif PLATFORM == PLATFORM_M482ZIDAE
void SysTick_Init(void)
  {
    SysTick->VAL = 0;
    SysTick->LOAD =  SYSTICK_CLOCK_480; 
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | //set hclk as source
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;
  }
#endif

extern ECODE setup()
{       
  SYS_UnlockReg();
  
  #if PLATFORM == PLATFORM_NANO120SERIES 
    CLK_EnableXtalRC(CLK_PWRCTL_HXT_EN_Msk); // turn on HXT
    CLK_WaitClockReady(CLK_CLKSTATUS_HXT_STB_Msk);
    CLK_SetCoreClock(NANO120CLOCK);
    NVIC_EnableIRQ(SysTick_IRQn);

  #elif PLATFORM == PLATFORM_M482ZIDAE
    SYS_UnlockReg();
    
    /* Set XT1_OUT(PF.2) and XT1_IN(PF.3) to input mode */
    PF->MODE &= ~(GPIO_MODE_MODE2_Msk | GPIO_MODE_MODE3_Msk);

    /* Enable HXT clock (external XTAL 12MHz) */
    CLK_EnableXtalRC(CLK_PWRCTL_HXTEN_Msk);

    /* Wait for HXT clock ready */
    CLK_WaitClockReady(CLK_STATUS_HXTSTB_Msk);

    /* Set core clock as PLL_CLOCK from PLL */
    CLK_SetCoreClock(192000000);
    CLK->PCLKDIV = (CLK_PCLKDIV_APB0DIV_DIV2 | CLK_PCLKDIV_APB1DIV_DIV2); // PCLK divider set 2

    SystemCoreClockUpdate();
    //NVIC_EnableIRQ(SysTick_IRQn);
    
    
  #endif
  SysTick_Init();
  NVIC_EnableIRQ(SysTick_IRQn);
  SYS_LockReg();
  PLL_Freq = CLK_GetPLLClockFreq();
  HCLK_Freq = CLK_GetHCLKFreq();
  CPU_Freq = CLK_GetCPUFreq();
  oled_init();
  LedInit();
  uart_app_init();
  return 0;
}