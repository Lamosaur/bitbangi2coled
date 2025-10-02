#include "soft_I2C.h"
#include <stdint.h> // Include for standard integer types like uint8_t

// Enum for read/write operations to improve clarity
typedef enum {
    I2C_WRITE = 0,
    I2C_READ = 1
} i2c_rw_t;

// --- Forward declarations for static helper functions ---
static uint8_t i2c_write_and_check_ack(uint8_t byte);
static void i2c_send_ack_nack(uint8_t is_ack);


// --- Low-Level I2C Primitives ---

void delay_halfbit_time(uint32_t iterations) {
    uint32_t original_primask = __get_PRIMASK();
    __disable_irq(); // A more standard CMSIS function for disabling interrupts

    while (iterations-- > 0) {
        for (volatile uint32_t i = 0; i < I2C_DELAY_CALIB_VAL; i++) {
            __NOP();
        }
    }
    __set_PRIMASK(original_primask);
}

void i2c_init() {
    delay_halfbit_time(delay_2000); // Wait for any devices to power up

    #if PLATFORM == PLATFORM_M482ZIDAE
        GPIO_SetMode(SCL_port, SCL_pin_no, GPIO_MODE_OPEN_DRAIN);
        GPIO_SetMode(SDA_port, SDA_pin_no, GPIO_MODE_OPEN_DRAIN);
    #elif PLATFORM == PLATFORM_NANO120SERIES
        GPIO_SetMode(SCL_port, SCL_pin_no, GPIO_PMD_OPEN_DRAIN);
        GPIO_SetMode(SDA_port, SDA_pin_no, GPIO_PMD_OPEN_DRAIN);
    #endif

    // Set bus to idle state (SCL and SDA high)
    SCL_pin = HIGH;
    SDA_pin = HIGH;
    delay_halfbit_time(delay_2000);
}

void i2c_start() {
    SDA_pin = HIGH; // Ensure SDA is high before pulling it low
    SCL_pin = HIGH;
    delay_halfbit_time(delay_def);
    SDA_pin = LOW;  // START condition: SDA goes low while SCL is high
    delay_halfbit_time(delay_def);
    SCL_pin = LOW;  // Prepare for clocking out data
}

void i2c_stop() {
    SDA_pin = LOW; // Ensure SDA is low before raising SCL
    SCL_pin = LOW;
    delay_halfbit_time(delay_def);
    SCL_pin = HIGH;
    delay_halfbit_time(delay_def);
    SDA_pin = HIGH; // STOP condition: SDA goes high while SCL is high
    delay_halfbit_time(delay_def);
}

void i2c_send_bit(uint8_t bit) {
    SCL_pin = LOW;
    delay_halfbit_time(delay_def);
    SDA_pin = (bit) ? HIGH : LOW; // Set the data line

    // Data setup time delay
    #if PLATFORM == PLATFORM_M482ZIDAE
        for (volatile uint32_t i = 0; i < t_su_dat_; i++) {
            __NOP();
        }
    #endif

    SCL_pin = HIGH; // Clock high - slave reads the bit
    delay_halfbit_time(delay_def);
    SCL_pin = LOW;  // Clock low - end of bit transmission
    delay_halfbit_time(delay_def);
}

void i2c_send_byte(uint8_t byte) {
    // Send 8 bits, MSB first
    for (int i = 7; i >= 0; i--) {
        i2c_send_bit((byte >> i) & 0x01);
    }
}

uint8_t i2c_receive_byte() {
    uint8_t rx_byte = 0;
    SDA_pin = HIGH; // Master releases the SDA line

    for (int i = 7; i >= 0; i--) {
        SCL_pin = LOW;
        delay_halfbit_time(delay_def);
        SCL_pin = HIGH; // Clock high for slave to send data
        delay_halfbit_time(delay_def);

        rx_byte <<= 1;
        if (SDA_pin == HIGH) {
            rx_byte |= 0x01;
        }
    }
    SCL_pin = LOW; // Pull clock low after reading
    return rx_byte;
}

uint8_t i2c_check_ack() {
    SDA_pin = HIGH; // Release SDA line for slave to control
    SCL_pin = HIGH;
    delay_halfbit_time(delay_def);

    // Read ACK bit (LOW is ACK, which means success)
    // Return 1 for ACK (success), 0 for NACK (failure).
    uint8_t ack_status = (SDA_pin == LOW);

    SCL_pin = LOW;
    delay_halfbit_time(delay_def);
    return ack_status;
}

// --- High-Level I2C Transactions ---

void i2c_transmit(uint8_t slave_addr, uint8_t const data) {
    // This is now a convenience wrapper for the stream function
    i2c_transmit_stream(slave_addr, &data, 1);
}

void i2c_transmit_stream(uint8_t slave_addr, uint8_t const *data, uint8_t len) {
    i2c_start();

    // Send address with WRITE bit and check for ACK
    if (!i2c_write_and_check_ack((slave_addr << 1) | I2C_WRITE)) {
        i2c_stop(); // NACK received, abort
        return;
    }

    // Transmit each byte of data and check for ACK
    for (uint8_t i = 0; i < len; i++) {
        if (!i2c_write_and_check_ack(data[i])) {
            i2c_stop(); // NACK received, abort
            return;
        }
    }

    i2c_stop();
}

void i2c_receive(uint8_t slave_addr, uint8_t *data, uint8_t len) {
    uint8_t is_last_byte;
    i2c_start();

    // Send address with READ bit and check for ACK
    if (!i2c_write_and_check_ack((slave_addr << 1) | I2C_READ)) {
        i2c_stop(); // NACK received, abort
        return;
    }

    // Receive each byte of data
    for (uint8_t i = 0; i < len; i++) {
        data[i] = i2c_receive_byte();
        // Send ACK for all bytes except the last one, send NACK for the last one.
        is_last_byte = (i == (len - 1));
        i2c_send_ack_nack(!is_last_byte); // Send ACK (1) if not last, NACK (0) if last
    }

    i2c_stop();
}


// --- Device-Specific Functions (Consider moving to a separate driver file) ---
// These functions are specific to a device like an SSD1306 display.
// They don't belong in a generic soft_I2C library.

void i2c_write_data_stream(uint8_t slave_addr, uint8_t const *data, uint16_t len) {
    i2c_start();

    if (!i2c_write_and_check_ack((slave_addr << 1) | I2C_WRITE)) {
        i2c_stop();
        return;
    }
    // Sending a hardcoded command/data byte (e.g., 0x40 for SSD1306 data)
    if (!i2c_write_and_check_ack(0x40)) {
        i2c_stop();
        return;
    }

    for (uint16_t i = 0; i < len; i++) {
        if (!i2c_write_and_check_ack(data[i])) {
            i2c_stop();
            return;
        }
    }
    i2c_stop();
}


// --- Static Helper Functions ---

/**
 * @brief Sends a byte and checks for an ACK from the slave.
 * @param byte The byte to send.
 * @return 1 if ACK was received, 0 otherwise.
 */
static uint8_t i2c_write_and_check_ack(uint8_t byte) {
    i2c_send_byte(byte);
    return i2c_check_ack();
}

/**
 * @brief Sends an ACK or a NACK bit to the slave.
 * @param is_ack Set to 1 to send ACK (SDA=LOW), 0 for NACK (SDA=HIGH).
 */
static void i2c_send_ack_nack(uint8_t is_ack) {
    SCL_pin = LOW;
    delay_halfbit_time(delay_def);

    SDA_pin = is_ack ? LOW : HIGH; // Set SDA for ACK or NACK
    delay_halfbit_time(delay_def);

    SCL_pin = HIGH; // Clock it out
    delay_halfbit_time(delay_def);

    SCL_pin = LOW; // Finish the cycle
    delay_halfbit_time(delay_def);
}