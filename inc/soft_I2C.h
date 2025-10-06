#ifndef _SOFT_I2C_H_
#define _SOFT_I2C_H_

#include "includes.h"
#include "configs.h"

// Function Prototypes
void delay_halfbit_time(uint32_t iterations);
void i2c_init();
void i2c_start();
void i2c_stop();
void i2c_send_bit(uint8_t obit);
void i2c_send_byte(uint8_t byte);
uint8_t i2c_receive_byte();
uint8_t i2c_check_ack();
void i2c_send_ack();
void i2c_send_nack();
void i2c_transmit(uint8_t slave_addr, uint8_t const data);
void i2c_transmit_stream(uint8_t slave_addr, uint8_t const *data, uint8_t len);
void i2c_write_data(uint8_t slave_addr, uint8_t const data);
void i2c_write_data_stream(uint8_t slave_addr, uint8_t const *data, uint16_t len);
void i2c_receive(uint8_t slave_addr, uint8_t *data, uint8_t len);
void pulse_test();

#if PLATFORM == PLATFORM_M482ZIDAE
#define I2C_DELAY_CALIB_VAL   ((uint32_t)84) //   5 us 
#define t_su_dat_ ((uint32_t)10) //625 ns

#elif PLATFORM == PLATFORM_NANO120SERIES
#define I2C_DELAY_CALIB_VAL   ((uint32_t)11) //   5 us 
#define t_su_dat_ ((uint32_t)3) //625 ns

#endif

#define delay_100 ((uint8_t) 20)
#define delay_2000 ((uint32_t) 3200) // 30ms, 20ms is too little
#define delay_5 ((uint8_t) 2)
#define delay_def ((uint8_t) 1)
#define HIGH 1
#define LOW 0
#define SSD1306_DATA_COMMAND (uint8_t) 0x40



#endif // _SOFT_I2C_H_
