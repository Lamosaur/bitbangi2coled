#ifndef ERROR_CODES_H
#define ERROR_CODES_H

#include <stdint.h>

// Base error codes
// #define BASE_OK              0x0000
// #define BASE_ERROR           0x0001
// #define BASE_TIMEOUT         0x0002
// #define BASE_MEMORY_ERROR    0x0003
// #define BASE_HARDWARE_ERROR  0x0004
// #define BASE_INVALID_PARAM   0x0005
// #define BASE_BUSY            0x0006

typedef enum { /*System ERROR*/
    BASE_ECODE_OK =             0x0000,
    BASE_ECODE_ERROR =          0x0001,
    BASE_ECODE_TIMEOUT =        0x0002,
    BASE_ECODE_MEMORY_ERROR =   0x0003,
    BASE_ECODE_HARDWARE_ERROR = 0x0004,
    BASE_ECODE_INVALID_PARAM =  0x0005,
    BASE_ECODE_BUSY =           0x0006
} BASE_ECODE;

// Error category masks
#define ERROR_CATEGORY_MASK     0xFF00
#define ERROR_CODE_MASK         0x00FF

// Error categories
#define UART_CATEGORY           0x0100
#define SPI_CATEGORY            0x0200  
#define I2C_CATEGORY            0x0300
#define ADC_CATEGORY            0x0400
#define GPIO_CATEGORY           0x0500
#define TIMER_CATEGORY          0x0600
#define SYSTEM_CATEGORY         0x0700

// Helper macros
#define IS_ERROR(code)       ((code) != BASE_ECODE_OK)
#define IS_SUCCESS(code)     ((code) == BASE_ECODE_OK)
#define GET_CATEGORY(code)   ((code) & ERROR_CATEGORY_MASK)
#define GET_ERROR_CODE(code) ((code) & ERROR_CODE_MASK)

// ================= ERROR HANDLER MACROS =================

/**
 * Execute function and check result, return on error
 * Usage: TRY_RETURN(function_call());
 */
#define TRY_RETURN(func_call) \
    do { \
        uint16_t _result = (func_call); \
        if (IS_ERROR(_result)) { \
            return _result; \
        } \
    } while (0)

/**
 * Execute function and check result, goto label on error
 * Usage: TRY_GOTO(function_call(), error_cleanup);
 */
#define TRY_GOTO(func_call, error_label) \
    do { \
        uint16_t _result = (func_call); \
        if (IS_ERROR(_result)) { \
            _last_error = _result; \
            goto error_label; \
        } \
    } while (0)

/**
 * Execute function and check result, call handler on error
 * Usage: TRY_HANDLE(function_call(), handle_error(result));
 */
#define TRY_HANDLE(func_call, error_handler) \
    do { \
        uint16_t _result = (func_call); \
        if (IS_ERROR(_result)) { \
            error_handler(_result); \
        } \
    } while (0)

/**
 * Execute function and check result, log and continue
 * Usage: TRY_LOG(function_call(), "Function failed");
 */
#define TRY_LOG(func_call, error_message) \
    do { \
        uint16_t _result = (func_call); \
        if (IS_ERROR(_result)) { \
            log_error(_result, error_message, __FILE__, __LINE__); \
        } \
    } while (0)

/**
 * Execute function and check result, reset on critical error
 * Usage: TRY_CRITICAL(function_call(), CRITICAL_ERROR_MASK);
 */
#define TRY_CRITICAL(func_call, critical_mask) \
    do { \
        uint16_t _result = (func_call); \
        if (IS_ERROR(_result)) { \
            if ((_result & critical_mask) != 0) { \
                system_reset(); \
            } \
        } \
    } while (0)

// Global error tracking
extern uint16_t _last_error;

// Function declarations
void handle_error(uint16_t error_code);
void log_error(uint16_t error_code, const char* message, const char* file, int line);
void system_reset(void);

#endif // ERROR_CODES_H