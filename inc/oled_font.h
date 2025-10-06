#ifndef OLED_FONT_H
#define OLED_FONT_H

#include <stdint.h>

// Font properties
#define FONT_WIDTH      5
#define FONT_HEIGHT     8
#define FONT_START_CHAR 32 // ASCII ' ' (Space)
#define FONT_END_CHAR   126 // ASCII '~' (Tilde)

// The character lookup macro is now simpler as it returns the array row index
#define FONT_CHAR_INDEX(c) (((c) >= FONT_START_CHAR && (c) <= FONT_END_CHAR) ? \
                             ((c) - FONT_START_CHAR) : 0)

// The font array declaration
extern const uint8_t font_5x8[][FONT_WIDTH];  

#endif // OLED_FONT_H