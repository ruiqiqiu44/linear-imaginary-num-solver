#ifndef DISPLAY_H
#define DISPLAY_H


// Function declarations (prototypes)
uint8_t extract_8bit_32(uint32_t data, uint8_t end, uint8_t start);
uint8_t extract_8bit_16(uint16_t data, uint8_t end, uint8_t start);
void colour_converter(uint32_t og_colour, uint8_t *colour_ptr);

void lcd_reset(void);
void lcd_write_data(const uint8_t *data, size_t len);
void lcd_write_cmd(const uint8_t *cmd);
void lcd_init(void);
void lcd_fill_screen(const uint8_t *colour);
void lcd_fill_window(const uint8_t *colour, uint16_t x0, uint16_t x1, uint16_t y0, uint16_t y1);
void lcd_write_cursor(const uint8_t *colour, uint8_t x, uint8_t y);
void lcd_erase_cursor(const uint8_t *colour, uint8_t x, uint8_t y);

#endif