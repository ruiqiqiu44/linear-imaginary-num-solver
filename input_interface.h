#ifndef INPUT_INTERFACE
#define INPUT_INTERFACE

typedef enum {
  INPUT_0,
  INPUT_1,
  INPUT_2,
  INPUT_3,
  INPUT_4,
  INPUT_5,
  INPUT_6,
  INPUT_7,
  INPUT_8,
  INPUT_9,
  INPUT_I = 0x69,
  INPUT_LEFT_BRACKET = 0x28,
  INPUT_RIGHT_BRACKET = 0x29,
  INPUT_ADDITION = 0x2B,
  INPUT_SUBTRACTION = 0x2D,
  INPUT_MULTIPLICATION = 0x78,
  INPUT_DIVISION = 0x2F,
  INPUT_UP = 0x48,
  INPUT_RIGHT = 0x4D,
  INPUT_DOWN = 0x50,
  INPUT_LEFT = 0x4B
} INPUT_TYPE;

typedef struct{
  uint8_t pos_x;
  uint8_t pos_y;
} POSITION;

INPUT_TYPE read_usb(POSITION *pos_ptr, uint8_t *colour, uint8_t *bg_colour);

#endif