#include "pico/stdlib.h"
#include "hardware/spi.h"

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

  for (uint32_t i = 0; i < 240 * 320; i++) {
    lcd_write_data(colour, 2);

  }
}

int main(){
  lcd_init();
  lcd_fill_screen((const uint8_t[]){0x00, 0xFF});

  return 0;
}

