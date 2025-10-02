#include "uartcontrol.h"


ECODE uart_app_init() 
{
    UartConfig uart_config = 
    {
        .baud_rate = 9600,
        .data_bits = 8,
        .stop_bits = 1,
        .parity = 0
    };
    
#if PLATFORM == PLATFORM_NANO120SERIES
    UartStatus status = uart_init(UART1, 9600);
#elif PLATFORM == PLATFORM_M262ZIAAE
    UartStatus status = uart_init(UART2, &uart_config);
#elif PLATFORM == PLATFORM_M482ZIDAE 
    UartStatus status = uart_init(UART2, 9600);
#endif
    uart_handle_error(status);
    mode = 1;
    return BASE_ECODE_OK;
  
}
void uart_handle_error(UartStatus status) {
    if (status == UART_TIMEOUT) {
        // Application-specific handling: log, retry, alert, etc.
        log_error(status, "UART receive timeout", __FILE__, __LINE__);
        // Optionally: retry or notify user/system
    } else if (IS_ERROR(status)) {
        // Handle other errors
        log_error(status, "UART error", __FILE__, __LINE__);
    }
}

void uart_receive_with_handling(uint8_t uart_num, uint8_t* buffer, uint16_t* length, uint32_t timeout_ms) {
    UartStatus status = uart_receive(uart_num, buffer, length, timeout_ms);
    if (IS_ERROR(status)) {
        uart_handle_error(status);
    }
}

void uart_draw_oled() 
{
    clear_display();
    for (int i = 0; i < MAX_DATA_SIZE; i++)
    {
        draw_char_5x8(i, 0, rxBuffer[i]);
    }
    refresh_display();
    
}
void oled_test()
{
  clear_display();
  for (int i = 0; i < 2; i++) 
  {
    draw_char_5x8(i,0,'a');
    
  }
  refresh_display();
}
void uart_loop() 
{
  while (1) 
  {
    //UART_Write(UART1, (uint8_t*)"T", 1);
    
    //mode = 2;
    if (mode == 1)
    {
        //processLED(UART1);
      PA6 = 0;
    } 
    else if (mode == 2)
    {   
      clear_display();
      uart_draw_oled();
    }
      //processLED(UART1);

  }
}