#include "oled_font.h"
#include "includes.h"
#include "soft_I2C.h"

// Define general purpose constants with const.

/**
 * @brief SSD1306 LCD driver commands.
 *
 * This enum consolidates all command-related constants for the SSD130roller
 */

#define SLAVE_ADDRESS           0x3C
#define SSD1306_WIDTH           128
#define SSD1306_HEIGHT          64
#define BUFFER_SIZE             (uint16_t)((SSD1306_WIDTH * SSD1306_HEIGHT) / 8)
enum ESsd1306Commands
{
    // Fundamental Commands
    SSD1306_DISPLAY_OFF = 0xAE,
    SSD1306_DISPLAY_ON = 0xAF,
    SSD1306_NORMAL_DISPLAY = 0xA6,
    SSD1306_INVERT_DISPLAY = 0xA7,
    SSD1306_DISPLAY_ALL_ON_RESUME = 0xA4,
    SSD1306_DISPLAY_ALL_ON_IGNORE = 0xA5,
    SSD1306_NOP = 0xE3,

    // Addressing Commands
    SSD1306_SET_MEMORY_MODE = 0x20,
    SSD1306_COLUMN_ADDR = 0x21,
    SSD1306_PAGE_ADDR = 0x22,
    SSD1306_SET_START_LINE = 0x40, // + 0..63
    SSD1306_SET_LOW_COLUMN = 0x00,
    SSD1306_SET_HIGH_COLUMN = 0x10,
    SSD1306_SET_PAGE = 0xB0, // + 0..7

    // Hardware Configuration Commands
    SSD1306_SET_CONTRAST = 0x81,
    SSD1306_CHARGE_PUMP = 0x8D,
    SSD1306_SET_SEGMENT_REMAP = 0xA1, // A0 or A1
    SSD1306_SET_MULTIPLEX = 0xA8,
    SSD1306_SET_COM_PINS = 0xDA,
    SSD1306_SET_DISPLAY_OFFSET = 0xD3,
    SSD1306_COM_SCAN_INC = 0xC0,
    SSD1306_COM_SCAN_DEC = 0xC8,

    // Timing and Driving Scheme Commands
    SSD1306_SET_DISPLAY_CLOCK_DIV = 0xD5,
    SSD1306_PRECHARGE_PERIOD = 0xD9,
    SSD1306_VCOMH_DESELECT = 0xDB,
    SSD1306_SWITCH_CAP_VCC = 0x02, // 0x02 external, 0x01 internal
};

/** SSD1306 supported memory modes. */
enum ESsd1306MemoryMode
{
    HORIZONTAL_ADDRESSING_MODE  = 0x00,
    VERTICAL_ADDRESSING_MODE    = 0x01,
    PAGE_ADDRESSING_MODE        = 0x02,
};

void clear_display();
void draw_pixel(uint8_t x, uint8_t y, uint8_t color);
void refresh_display();
void oled_start();



void draw_char_5x8(uint16_t column, uint16_t page, uint8_t c);