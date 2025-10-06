#ifndef UART_P_H
#define UART_P_H

#include "ecodes.h"
#include "includes.h"
#include <stdint.h>

#define FRAME_TIMEOUT_MS 1000
#define FRAME_SIZE 18
#define MAX_DATA_SIZE 16
#define startByte 0x90
#define stopByte  0x8F

typedef enum  
{
STATE_WAIT_START,
STATE_READ_LENGTH,
STATE_READ_DATA,
STATE_READ_CHECKSUM,
STATE_READ_STOP
} State;

extern uint16_t _last_error;
extern State currentState ;
extern uint8_t expectedLength ;
extern uint8_t rxBuffer[];
extern uint8_t rxIndex;
extern uint8_t rxChecksum ;
extern volatile uint32_t millis;
extern volatile uint32_t millis500;
extern volatile uint32_t lastByteTime;
extern volatile uint8_t frameReady;
extern volatile uint8_t stringReady;
extern volatile uint8_t receiveCounter;

// UART-specific error codes
typedef enum 
{
    UART_OK = BASE_ECODE_OK,
    UART_TIMEOUT = UART_CATEGORY | 0x01,
    UART_FRAMING_ERROR,
    UART_OVERRUN_ERROR,
    UART_NOISE_ERROR,
    UART_BUFFER_FULL,
    UART_BUFFER_EMPTY,
    UART_HARDWARE_FAULT
} UartStatus;

// UART configuration
typedef struct 
{
    uint32_t baud_rate;
    uint8_t data_bits;
    uint8_t stop_bits;
    uint8_t parity;
} UartConfig;

// Critical error mask for UART
#define UART_CRITICAL_ERRORS (UART_HARDWARE_FAULT)

// Function declarations
UartStatus uart_init(UART_T* uart_num, uint8_t baud);
UartStatus uart_transmit(uint8_t uart_num, const uint8_t* data, uint16_t length);
UartStatus uart_receive(uint8_t uart_num, uint8_t* buffer, uint16_t* length, uint32_t timeout);

#endif // UART_DRIVER_H