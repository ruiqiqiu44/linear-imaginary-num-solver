#include <stdio.h>
#include <pico/stdlib.h>

/*
config:
all physcial pin

VCC	36
GND	38
DIN	25
SCK	24
CS	Chip Select	SPI Chip Select (active low). 27
RST	Reset	Hardware Reset (active low). 22
DC	Data / Command	Mode selector (sometimes labeled RS or A0). 26
BL	21


*/

// int main()
// {
//     stdio_init_all();

//     while (true) {
//         printf("Hello, world!\n");
//         sleep_ms(1000);
//     }
// }
