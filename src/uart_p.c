#include "uart_p.h"
#include "ecodes.h"
#include <string.h>

volatile uint8_t frameReady = 0;
State currentState = STATE_WAIT_START;
uint8_t expectedLength = 0;
uint8_t rxBuffer[MAX_DATA_SIZE] = {0};
//uint8_t dataBuffer[MAX_DATA_SIZE] = {0};
uint8_t rxIndex = 0;
uint8_t rxChecksum = 0;
uint8_t mode = 0;
volatile uint32_t millis = 0;
volatile uint32_t millis500 = 0;
volatile uint32_t lastByteTime = 0;

volatile uint8_t receiveCounter = 0;

UartStatus uart_init(UART_T* uart, uint8_t baud)
{
  
#if PLATFORM == PLATFORM_NANO120SERIES
  // Enable UART clock
  if (uart == UART0)
  {
    CLK->APBCLK |= CLK_APBCLK_UART0_EN;
  }
  else if (uart == UART1)
  {
    CLK->APBCLK |= CLK_APBCLK_UART1_EN;
  } 
  else 
  {
    return BASE_ECODE_INVALID_PARAM;
  }
  CLK_EnableModuleClock(UART1_MODULE);
  CLK_SetModuleClock(UART1_MODULE, CLK_CLKSEL1_UART_S_HXT, CLK_UART_CLK_DIVIDER(1));
  

  SYS->PA_L_MFP &= ~(SYS_PA_L_MFP_PA3_MFP_Msk | SYS_PA_L_MFP_PA2_MFP_Msk); 
  SYS->PA_L_MFP |= (SYS_PA_L_MFP_PA3_MFP_UART1_TX | SYS_PA_L_MFP_PA2_MFP_UART1_RX); 
  
  
  UART_ClearIntFlag(UART1, UART_ISR_BUF_ERR_IS_Msk);
  while (UART_GET_INT_FLAG(UART1, UART_ISR_RDA_IS_Msk/*receive data available flag*/)) {
      UART_READ(UART1); // Read and discard any pending data
      UART_ClearIntFlag(UART1, UART_ISR_BUF_ERR_IS_Msk);
  }

//  #define RX_DIS 2
//  UART1->CTL |= (1UL << 2);
//  #define RX_RST 0
//  UART1->CTL |= (1UL << 0);
//  UART1->FSR = (1UL << 0) | (1UL << 4) | (1UL << 5) | (1UL << 6);
//  UART1->CTL &= ~(1UL << 2);
  SYS_UnlockReg();
  
  NVIC_EnableIRQ(UART1_IRQn);
  UART_EnableInt(UART1, UART_IER_RDA_IE_Msk);
  SYS_LockReg();
  UART_Open(UART1, 9600);
  while (UART_GET_INT_FLAG(UART1, UART_ISR_RDA_IS_Msk/*receive data available flag*/)) {
      UART_READ(UART1); // Read and discard any pending data
      UART_ClearIntFlag(UART1, UART_ISR_BUF_ERR_IS_Msk);
  }
  

#elif PLATFORM == PLATFORM_M482ZIDAE
  
   /* Select UART module clock source as HXT and UART module clock divider as 1 */
  CLK_SetModuleClock(UART1_MODULE, CLK_CLKSEL1_UART1SEL_HXT, CLK_CLKDIV0_UART1(1));

  /* Enable UART module clock */
  CLK_EnableModuleClock(UART1_MODULE);
  
  /*reset Module*/
  SYS_ResetModule(UART1_RST);
  
  /* Set GPB multi-function pins for UART0 RXD and TXD */
  SYS->PA_L_MFP &= ~(SYS_PA_L_MFP_PA3_MFP_Msk | SYS_PA_L_MFP_PA2_MFP_Msk);
  SYS->PA_L_MFP |= (SYS_PA_L_MFP_PA3_MFP_UART1_TX | SYS_PA_L_MFP_PA2_MFP_UART1_RX);
  
  NVIC_EnableIRQ(UART1_IRQn);
  UART_EnableInt(uart, UART_INTEN_RDAIEN_Msk); // RX data available
  
  UART_Open(uart, 9600);
  while (UART_GET_INT_FLAG(UART1, UART_INTSTS_RDAINT_Msk/*receive data available flag*/)) {
      UART_READ(UART1); // Read and discard any pending data
      UART_ClearIntFlag(UART1, UART_ISR_BUF_ERR_IS_Msk);
  }

#endif

  return UART_OK;
}

UartStatus uart_transmit(uint8_t uart_num, const uint8_t *data, uint16_t length)
{
  if (data == NULL || length == 0)
  {
    return BASE_ECODE_INVALID_PARAM;
  }

  return UART_OK;
}

UartStatus uart_receive(uint8_t uart_num, uint8_t *buffer, uint16_t *length, uint32_t timeout_ms)
{
  if (buffer == NULL || length == NULL)
  {
    return BASE_ECODE_INVALID_PARAM;
  }

  uint16_t received = 0;
  uint32_t timeout = timeout_ms * 1000; // Convert to cycles

  while (received < *length)
  {

  }

  return UART_OK;
}
int CheckSum() 
{
  uint16_t sum = 0;
  for (int i = 0; i < expectedLength; i++) 
  {
    sum += rxBuffer[i];
  }
  return (((sum + rxChecksum) & 0xFF) == 0xFF);
}


//  
//  //UART_Write(UART0, (uint8_t*)"int", 8);
//  lastByteTime = millis;
//  if (UART_GET_INT_FLAG(UART0, UART_ISR_RDA_IS_Msk))
//  {
//    uint8_t u8Data = UART_READ(UART0);
//    // Debug: echo received byte as hex
//    // char debugMsg[10];
//    // sprintf(debugMsg, "RX: %02X\r\n", u8Data);
//    //UART_Write(UART0, (uint8_t*)u8Data, 8);
//    handle_error(UART_TIMEOUT);
//    switch (currentState)
//    {
//    case STATE_WAIT_START:
//      if (u8Data == startByte)
//      {
//        rxIndex = 0;
//        currentState = STATE_READ_LENGTH;
//      }
//      break;
//
//    case STATE_READ_LENGTH:
//      expectedLength = u8Data;
//      if (expectedLength > FRAME_SIZE || expectedLength < 1)
//      {
//        UART_Write(UART0, (uint8_t *)"invalid_length\r\n", 15);
//        currentState = STATE_WAIT_START;
//      }
//      else
//      {
//        currentState = STATE_READ_DATA;
//      }
//      break;
//
//    case STATE_READ_DATA:
//      if (rxIndex < FRAME_SIZE)
//      { // Add bounds check
//        rxBuffer[rxIndex++] = u8Data;
//        if (rxIndex >= expectedLength)
//        {
//          currentState = STATE_READ_CHECKSUM;
//        }
//      }
//      else
//      {
//        currentState = STATE_WAIT_START; // Reset on overflow
//      }
//      break;
//
//    case STATE_READ_CHECKSUM:
//      rxChecksum = u8Data;
//      currentState = STATE_READ_STOP;
//      break;
//
//    case STATE_READ_STOP:
//      if (u8Data == stopByte)
//      {
//        if (CheckSum())
//        {
//          frameReady = 1; // good frame
//        }
//        else
//        {
//          UART_Write(UART0, (uint8_t *)"invalid_checksum\r\n", 17);
//        }
//      }
//      else
//      {
//        UART_Write(UART0, (uint8_t *)"invalid_stop_byte\r\n", 19);
//      }
//      currentState = STATE_WAIT_START;
//      break;
//
//    default:
//      currentState = STATE_WAIT_START;
//      break;
//    }
//  }
//}
void UART1_IRQHandler(void)
{
  receiveCounter++;
  PA6 = 1;
  UART_WRITE(UART1, (uint8_t)'J');
  UART_Write(UART1, (uint8_t*)"T", 1);
  lastByteTime = millis;
#if PLATFORM == PLATFORM_M262ZIAAE
  if (UART_GET_INT_FLAG(UART1, UART_INTSTS_RDAINT_Msk))
#elif  PLATFORM == PLATFORM_M482ZIDAE
  if (UART_GET_INT_FLAG(UART1, UART_INTSTS_RDAINT_Msk))
#elif PLATFORM == PLATFORM_NANO120SERIES
  if (UART_GET_INT_FLAG(UART1, UART_ISR_RDA_IS_Msk))
#endif
  {
    uint8_t u8Data = UART_READ(UART1);
    // Debug: echo received byte as hex
    // char debugMsg[10];
    // sprintf(debugMsg, "RX: %02X\r\n", u8Data);
    UART_Write(UART1, (uint8_t*)u8Data, 8);
    //handle_error(UART_TIMEOUT);
    switch (currentState)
    {
    case STATE_WAIT_START:
      if (u8Data == startByte)
      {
        rxIndex = 0;
        currentState = STATE_READ_LENGTH;
      }
      break;

    case STATE_READ_LENGTH:
      expectedLength = u8Data;
      if (expectedLength > FRAME_SIZE || expectedLength < 1)
      {
        UART_Write(UART1, (uint8_t *)"invalid_length\r\n", 15);
        currentState = STATE_WAIT_START;
      }
      else
      {
        currentState = STATE_READ_DATA;
      }
      break;

    case STATE_READ_DATA:
      if (rxIndex < FRAME_SIZE)
      { // Add bounds check
        rxBuffer[rxIndex++] = u8Data;
        if (rxIndex >= expectedLength)
        {
          currentState = STATE_READ_CHECKSUM;
        }
      }
      else
      {
        currentState = STATE_WAIT_START; // Reset on overflow
      }
      break;

    case STATE_READ_CHECKSUM:
      rxChecksum = u8Data;
      currentState = STATE_READ_STOP;
      break;

    case STATE_READ_STOP:
      if (u8Data == stopByte)
      {
        if (CheckSum())
        {
          frameReady = 1; // good frame
        }
        else
        {
          UART_Write(UART1, (uint8_t *)"invalid_checksum\r\n", 17);
        }
      }
      else
      {
        UART_Write(UART1, (uint8_t *)"invalid_stop_byte\r\n", 19);
      }
      currentState = STATE_WAIT_START;
      break;

    default:
      currentState = STATE_WAIT_START;
      break;
    }
  }
}

//void UART1_IRQHandler(void)
//{
//  UART_READ(UART1);
//  UART_WRITE(UART1, (uint8_t)'J');
//  PA6 = 1;
//}

