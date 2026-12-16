#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "display.h"
#include "input_interface.h"

int main(){
  lcd_init();
  stdio_init_all();

  uint8_t colour_ptr[2];
  uint8_t bg_colour_ptr[2];
  uint32_t colour =  0xFF00;
  POSITION pos = {0};
  colour_converter(colour,bg_colour_ptr);
  lcd_fill_screen(bg_colour_ptr);
  // lcd_fill_screen((const uint8_t[]){0x00, 0x0F});
  colour_converter(0x00008B,colour_ptr);

  for (uint8_t i = 0; i < 4; i++){
    for (uint8_t x = 0; x < 3; x++){
      if (i == 3){
        lcd_fill_window(colour_ptr, 50*x + 90, 50*x +91, 70 * (i) + 20, 70 * (i)+70);
      }else{
        lcd_fill_window(colour_ptr, 50*x + 90, 50*x +91, 60 * (i) + 20, 60 * (i)+70);
      }
      
    }
  }

  lcd_fill_window(colour_ptr, 70, 219, 205, 206);
  lcd_write_cursor(colour_ptr, pos.pos_x, pos.pos_y);


  while (true){
    // tight_loop_contents();
    read_usb(&pos, colour_ptr, bg_colour_ptr);


  }

  return 0;
}

