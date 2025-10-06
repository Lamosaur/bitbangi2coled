#include "includes.h"
#include "ecodes.h"
#include "macros.h"
#include "oled_control.h"
#include "ledcontrol.h"

ECODE uart_app_init();
void uart_handle_error(UartStatus status);
void uart_receive_with_handling(uint8_t uart_num, uint8_t* buffer, uint16_t* length, uint32_t timeout_ms);
void uart_draw_oled();
void uart_loop();
void clear_rxBuffer();
