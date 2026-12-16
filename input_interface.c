#include "pico/stdlib.h"
#include <stdio.h>
#include "input_interface.h"
#include "display.h"

INPUT_TYPE read_usb(POSITION *pos_ptr, uint8_t *colour, uint8_t *bg_colour){
  int input = stdio_getchar_timeout_us(1000);
        if (input!=PICO_ERROR_TIMEOUT)
        {
            if(input == INPUT_UP){
              lcd_erase_cursor(bg_colour, pos_ptr -> pos_x, pos_ptr -> pos_y);
              
              uint8_t x = pos_ptr -> pos_x;
              pos_ptr -> pos_x = (x == 2) ? 2: x + 1;
              lcd_write_cursor(colour, pos_ptr -> pos_x, pos_ptr -> pos_y);
              
            }else if(input == INPUT_DOWN){
              lcd_erase_cursor(bg_colour, pos_ptr -> pos_x, pos_ptr -> pos_y);
              uint8_t x = pos_ptr -> pos_x;
              pos_ptr -> pos_x = (x == 0) ? 0: x - 1;
              lcd_write_cursor(colour, pos_ptr -> pos_x, pos_ptr -> pos_y);

            }else if (input == INPUT_RIGHT){
              lcd_erase_cursor(bg_colour, pos_ptr -> pos_x, pos_ptr -> pos_y);


              uint8_t y = pos_ptr -> pos_y;
              pos_ptr -> pos_y = (y == 3) ? 3: y + 1;
              lcd_write_cursor(colour, pos_ptr -> pos_x, pos_ptr -> pos_y);

            }else if (input == INPUT_LEFT){
              lcd_erase_cursor(bg_colour, pos_ptr -> pos_x, pos_ptr -> pos_y);
              uint8_t y = pos_ptr -> pos_y;
              pos_ptr -> pos_y = (y == 0) ? 0: y - 1;
              lcd_write_cursor(colour, pos_ptr -> pos_x, pos_ptr -> pos_y);

            }

            
        }
}

