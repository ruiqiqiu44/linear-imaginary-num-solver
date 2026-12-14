#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "display.h"

/*
datasheet: https://newhavendisplay.com/content/datasheets/ST7789V.pdf


*/

#define SPI_PORT spi0
#define PIN_SCK  18
#define PIN_DIN 19
#define PIN_CS   17
#define PIN_DC   16
#define PIN_RST  14
#define PIN_BL 15

void colour_converter(uint32_t og_colour, uint8_t *colour_ptr){
  //convert rgb888 to rgb565 along with big endian byte order correctness
  //colour ptr is an array with len 2

  uint8_t red = extract_8bit_32(og_colour, 23, 16) >> 3;
  uint8_t green = extract_8bit_32(og_colour, 15, 8) >> 2;
  uint8_t blue = extract_8bit_32(og_colour, 7, 0) >> 3;

  uint16_t copy = (red << 11) | (green << 5) | (blue);
  colour_ptr[0] = extract_8bit_16(copy, 15, 8);
  colour_ptr[1] = extract_8bit_16(copy, 7, 0);


}

uint8_t extract_8bit_32(uint32_t data, uint8_t end, uint8_t start){
  uint32_t mask = ((1UL << (end - start + 1)) - 1) << start;
  uint32_t extracted = (data & mask) >> start;


  return (uint8_t) extracted;
}

uint8_t extract_8bit_16(uint16_t data, uint8_t end, uint8_t start){
  uint16_t mask = ((1UL << (end - start + 1)) - 1) << start;
  uint16_t extracted = (data & mask) >> start;


  return (uint8_t) extracted;
}

uint8_t* revert_bytes(uint8_t *ptr, uint8_t len){
  uint8_t copy[len];
  for (uint8_t i = 0; i < len; i++){
    copy[i] = ptr[i];
  }

  uint8_t count = 0;

  for (uint8_t i = len; i > 0; i--){
    ptr[count] = copy[i - 1];
    count ++;
  }

  return ptr;
  
}

void lcd_reset() {
  gpio_put(PIN_RST, 0);
  sleep_ms(50);
  gpio_put(PIN_RST, 1);
  sleep_ms(50);
}

void lcd_write_data (const uint8_t *data, size_t len){
  gpio_put (PIN_DC, 1);
  gpio_put(PIN_CS,0);
  spi_write_blocking(SPI_PORT, data, len);
  gpio_put(PIN_CS, 1);
}

void lcd_write_cmd(const uint8_t *cmd){
  gpio_put(PIN_DC, 0);
  gpio_put(PIN_CS, 0);
  spi_write_blocking(SPI_PORT, cmd, 1);
  gpio_put(PIN_CS, 1);
}

void lcd_init(){
  spi_init(SPI_PORT, 10*1000*1000);
  gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
  gpio_set_function(PIN_DIN, GPIO_FUNC_SPI);
  

  uint32_t mask_pins = (1 << PIN_CS) | (1 << PIN_DC) | (1<< PIN_RST) | (1 << PIN_BL);
  gpio_init_mask(mask_pins);
  gpio_set_dir_masked(mask_pins, mask_pins);
  gpio_put(PIN_CS, 1); //active low
  gpio_put(PIN_BL, 1);

  lcd_reset();
  lcd_write_cmd((const uint8_t[]){0x01});
  sleep_ms(120);//reset is sent in sleep mode
  lcd_write_cmd((const uint8_t[]){0x11});
  sleep_ms(120);
  lcd_write_cmd((const uint8_t[]){0x3A});
  lcd_write_data((const uint8_t[]){0b01010101}, 1); // 2 bytes per pixel

  lcd_write_cmd((const uint8_t[]){0x2A});// column address set
  lcd_write_data((const uint8_t[]){0,0},2);
  lcd_write_data((const uint8_t[]){0x00, 0xEF},2);
  lcd_write_cmd((const uint8_t[]){0x2B});// row address set
  lcd_write_data((const uint8_t[]){0,0},2);
  lcd_write_data((const uint8_t[]){0x01, 0x3F},2);

  lcd_write_cmd((const uint8_t[]){0x21});
  lcd_write_cmd((const uint8_t[]){0x29});

  


  

  
}

void lcd_fill_screen(const uint8_t *colour) {
  lcd_write_cmd((const uint8_t[]){0x2C}); // Memory write (send ONCE)
  gpio_put(PIN_DC,1);
  gpio_put(PIN_CS,0);

  for (uint32_t i = 0; i < 240 * 320; i++) {
    spi_write_blocking(SPI_PORT,colour,2);

  }

  gpio_put(PIN_CS,1);
}


void lcd_fill_window(const uint8_t *colour, uint16_t x0, uint16_t x1, uint16_t y0, uint16_t y1){
  uint8_t x0_array [2] = {extract_8bit_16(x0,15,8), extract_8bit_16(x0,7,0)};
  uint8_t x1_array [2] = {extract_8bit_16(x1,15,8), extract_8bit_16(x1,7,0)};
  uint8_t y0_array [2] = {extract_8bit_16(y0,15,8), extract_8bit_16(y0,7,0)};
  uint8_t y1_array [2] = {extract_8bit_16(y1,15,8), extract_8bit_16(y1,7,0)};
  
  lcd_write_cmd((const uint8_t[]){0x2A});// column address set
  lcd_write_data(x0_array,2);
  lcd_write_data(x1_array,2);
  lcd_write_cmd((const uint8_t[]){0x2B});// row address set
  lcd_write_data(y0_array,2);
  lcd_write_data(y1_array,2);

  lcd_write_cmd((const uint8_t[]){0x2C});
  gpio_put(PIN_DC,1);
  gpio_put(PIN_CS,0);

  for (uint32_t i = 0; i < (x1 - x0 + 1) * (y1 - y0 + 1); i++) {
    spi_write_blocking(SPI_PORT,colour,2);

  }

  gpio_put(PIN_CS,1);

}

int main(){
  lcd_init();

  uint8_t colour_ptr[2];
  uint32_t colour =  0xFF00;
  colour_converter(colour,colour_ptr);
  lcd_fill_screen(colour_ptr);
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


  while (true){
    tight_loop_contents();

  }

  return 0;
}

