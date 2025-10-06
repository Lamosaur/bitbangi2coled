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
    UartStatus status = uart_init(UART1, 9600);
#endif
    uart_handle_error(status);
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
    clear_rxBuffer();
    for (int i = 1; i < MAX_DATA_SIZE; i++)
    {
        draw_char_5x8(i-1, 0, rxBuffer[i]);
    }
    refresh_display();
}

void oled_test()
{
  clear_display();
  for (int i = 0; i < 2; i++) 
  {
    draw_char_5x8(i,0,0x4F);
    
  }
  refresh_display();
}
void clear_rxBuffer()
{
    for (int i = 0; i < FRAME_SIZE; i++) 
    {
        rxBuffer[i] = 0;
    }
}
// void uart_loop() 
// {
//     clear_rxBuffer();
//     rxBuffer[0] = 0x4F;
//     rxBuffer[1] = 0x3f;
//     rxBuffer[2] = 0x64;
//     rxBuffer[3] = 0x32;

//     oled_test();
//     uart_draw_oled();

// }
void uart_loop() 
{
    clear_rxBuffer();
    rxBuffer[1] = (uint8_t)'s';
    rxBuffer[2] = (uint8_t)'t';
    rxBuffer[3] = (uint8_t)'a';
    rxBuffer[4] = (uint8_t)'r';
    rxBuffer[5] = (uint8_t)'t';
    uint8_t mode = 0;
    uint8_t drawn = 0;
    uart_draw_oled();
    while (1) 
    {
        if (frameReady == 1) 
        {
        frameReady = 0;
        mode = rxBuffer[0];
        UART_Write(UART1, (uint8_t *)"Frame received\r\n", 15);
        drawn = 0;
        if (mode == (uint8_t)1)
        {
            led_mode = rxBuffer[1];
        }
        }
        switch (mode)
        {
        case (uint8_t)1:
            
            processLED(UART1);
            break;
        case (uint8_t)2:
        {
            if (drawn == (uint8_t)0 && stringReady == (uint8_t)1)
            {   
                UART_Write(UART1, (uint8_t*)"written", 7);
                uart_draw_oled();
                drawn = 1;
                stringReady = 0;
            } 
            break;
        }
        default:
        if (mode < 1 || mode > 3)
            //UART_Write(UART1, (uint8_t *)"Invalid mode\r\n", 14);
        mode = 1; // Reset to a default mode
        break;
        }
        processLED(UART1);
    }
}
