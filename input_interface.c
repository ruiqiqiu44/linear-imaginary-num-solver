#include "pico/stdlib.h"
#include <stdio.h>
#include "input_interface.h"

INPUT_TYPE read_usb(){
  int input = stdio_getchar_timeout_us(1000);
        if (input!=PICO_ERROR_TIMEOUT)
        {
            printf("%c",input);
        }
}

