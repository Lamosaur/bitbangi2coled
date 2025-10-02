#ifndef OLED_FONT_H
#define OLED_FONT_H

#include <stdint.h>

// Font properties
#define FONT_WIDTH      5
#define FONT_HEIGHT     8
#define FONT_START_CHAR 32  // ASCII ' ' (Space)
#define FONT_END_CHAR   126 // ASCII '~' (Tilde)
#define FONT_COUNT      (FONT_END_CHAR - FONT_START_CHAR + 1)
#define FONT_SIZE_BYTES (FONT_COUNT * FONT_WIDTH)

// Function to look up a character's starting index
#define FONT_INDEX(c) ((c) >= FONT_START_CHAR && (c) <= FONT_END_CHAR) ? \
                      (((c) - FONT_START_CHAR) * FONT_WIDTH) : 0

// The font array declaration
extern const uint8_t font_5x8[];  

#endif // OLED_FONT_H