#include "ledcontrol.h"

extern uint8_t led_mode = 1; // Default mode

ECODE LedInit()
{
#if PLATFORM == PLATFORM_NANO120SERIES
  GPIO_SetMode(PA, BIT5 | BIT6, GPIO_PMD_OUTPUT);
  #define LED1 PA5
  #define LED2 PA6

#elif PLATFORM == PLATFORM_M482ZIDAE 

  GPIO_SetMode(PC, BIT0 | BIT1, GPIO_MODE_OUTPUT); // change pins for LEDs here
  #define LED1 PC0
  #define LED2 PC1
  
#endif
//    UART_Write(UART0, (uint8_t*)"Hello!\r\n", 8);
  return 0;
}



void processLED(UART_T* uart) 
{

  //UART_Write(UART0, (uint8_t*)"Hello",5);
  if (currentState != STATE_WAIT_START && (millis - lastByteTime) > FRAME_TIMEOUT_MS) 
  {
  currentState = STATE_WAIT_START;
  UART_Write(uart, (uint8_t*)"timeout\r\n", 9);
  }
 
  // Process the current mode
  switch (led_mode) {
    case 1: 
      if (millis500 < 500) 
      {
        LED1 = 1;
        LED2 = 0;
      } 
      else 
      { 
        LED1 = 0;
        LED2 = 1;
        if (millis500 >= 1000) millis500 = 0;
      }
      break;
    case 2: 
      if (millis < 1000) 
      {
        LED1 = 1;
        LED2 = 0;
      } 
      else 
      { 
        LED1 = 0;
        LED2 = 1;
        if (millis >= 2000) millis = 0;
      }
      break;
    case 3: 
      if ((millis % 1000) < 500)      
      {
        LED1 = 1;
        LED2 = 1;
      } 
      else 
      {
        LED1 = 0;
        LED2 = 0;
      }
      break;
    default:
      UART_Write(UART1, (uint8_t*)"Invalid LED mode. Defaulting to 1", 32);
      led_mode = 1; // Reset to a default mode
      break;
  }
}