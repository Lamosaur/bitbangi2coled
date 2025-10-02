#include "ecodes.h"
#include <stdio.h>

// Global error tracking
uint16_t _last_error = BASE_ECODE_OK;

void handle_error(uint16_t error_code) {
    _last_error = error_code;
    
    switch (GET_CATEGORY(error_code)) {
        case UART_CATEGORY:
            printf("UART Error: 0x%02X\n", GET_ERROR_CODE(error_code));
            break;
        case SPI_CATEGORY:
            printf("SPI Error: 0x%02X\n", GET_ERROR_CODE(error_code));
            break;
        default:
            printf("Base Error: 0x%04X\n", error_code);
            break;
    }
}

void log_error(uint16_t error_code, const char* message, const char* file, int line) {
    _last_error = error_code;
    printf("LOG: %s (Error: 0x%04X) at %s:%d\n", message, error_code, file, line);
}

void system_reset(void) {
    printf("=== SYSTEM RESET INITIATED ===\n");
    // Actual hardware reset would go here
    while(1); // Hang for demonstration
}