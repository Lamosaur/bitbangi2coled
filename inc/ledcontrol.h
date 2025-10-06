#include "includes.h"
#include "uart_p.h"

ECODE LedInit();
void processLED(UART_T* uart);

extern uint8_t led_mode;