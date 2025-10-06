#include "oled_control.h"



uint8_t g_display_buffer[BUFFER_SIZE];

// This is the initBuffer based on the NSSD1306AL_CFGDEFAULT sequence.
const uint8_t initBuffer[] = {
      0x00, SSD1306_DISPLAY_OFF,
      0x00, SSD1306_SET_DISPLAY_CLOCK_DIV, 0x80,
      0x00, SSD1306_SET_MULTIPLEX, 0x3F,
      0x00, SSD1306_SET_DISPLAY_OFFSET, 0x00,
      0x00, SSD1306_SET_START_LINE | 0x00,
      0x00, SSD1306_CHARGE_PUMP, 0x14,
      0x00, SSD1306_SET_MEMORY_MODE, HORIZONTAL_ADDRESSING_MODE,
      0x00, SSD1306_SET_SEGMENT_REMAP,
      0x00, SSD1306_COM_SCAN_DEC,
      0x00, SSD1306_SET_COM_PINS, 0x12,
      0x00, SSD1306_SET_CONTRAST, 0xFF,
      0x00, SSD1306_PRECHARGE_PERIOD, 0xF1,
      0x00, SSD1306_VCOMH_DESELECT, 0x40,
      0x00, SSD1306_DISPLAY_ALL_ON_RESUME,
      0x00, SSD1306_NORMAL_DISPLAY,
      0x00, SSD1306_DISPLAY_ON,
      0x00, SSD1306_PAGE_ADDR, 0, 7,
      0x00, SSD1306_COLUMN_ADDR, 0, 127,// column start and end address
};
const uint8_t refresh_buffer[] =
{
    0x00, SSD1306_COLUMN_ADDR, 0x00, (SSD1306_WIDTH - 1), // End column (127)
    0x00, SSD1306_PAGE_ADDR, 0x00, 7 
};
  

void clear_display() 
{//send full buffer of 0s
  for (uint16_t i = 0; i < BUFFER_SIZE; i++) 
  {
        g_display_buffer[i] = 0x00;
  }
}

void draw_pixel(uint8_t x, uint8_t y, uint8_t color) 
{
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) 
    {
        return;
    }
    uint16_t buffer_index = x + (y / 8) * SSD1306_WIDTH;
    if (color) {
        // Set the bit to 1 (turn pixel on)
        g_display_buffer[buffer_index] |= (1 << (y % 8));
    } else {
        // Clear the bit to 0 (turn pixel off)
        g_display_buffer[buffer_index] &= ~(1 << (y % 8));
    }
};



void refresh_display() // Sends the contents of the display buffer to the SSD1306 to be rendered.
{   
    /* This command sets the column and page start/end addresses to the full display range.*/
    i2c_transmit_stream(SLAVE_ADDRESS, refresh_buffer,  sizeof(refresh_buffer));
    i2c_write_data_stream(SLAVE_ADDRESS, g_display_buffer, (uint16_t)BUFFER_SIZE);
}

void oled_init()
{

    i2c_init();
    i2c_transmit_stream(SLAVE_ADDRESS,initBuffer, sizeof(initBuffer));
    
    clear_display();
    refresh_display();
    // Draw a horizontal line using draw_pixel
    for (uint8_t x = 0; x < SSD1306_WIDTH; x++) 
    {
        draw_pixel(x, 32, 1);
    }
    
    // Draw a vertical line
    for (uint8_t y = 0; y < SSD1306_HEIGHT; y++) 
    {
        draw_pixel(64, y, 1);
    }
    refresh_display();
}


void draw_char_5x8(uint16_t column, uint16_t page, uint8_t c) {
    
    // Get the starting index of the character's bitmap in the array
    const uint8_t *font_idx = font_5x8[FONT_CHAR_INDEX(c)];
    column *= 6;
    // Load the 5 columns of the character data into buffer for vertical addressing 
    for (uint8_t i = 0; i < FONT_WIDTH; i++) {
        g_display_buffer[column + page*SSD1306_WIDTH] = font_idx[i];
        column++;
    }
    
    //  Add a 1-pixel gap (space) after the character for readability
    g_display_buffer[column+page*SSD1306_WIDTH] = 0x00;
}