#include <Arduino.h>
#include "nastty1306.h"

#if !defined(CH552) || F_CPU != 24000000UL || F_EXT_OSC != 0
#error "Select CH552 Board and 24 MHz (internal), 5V."
#endif

#define OLED_ADDRESS 0x3C  /* Seven-bit address. Some modules use 0x3D. */

static bool drawn;

static bool drawDemo(void) {
    if (!nastty1306_init(OLED_ADDRESS) ||
        !nastty1306_puts("CH552P / SSD1306") ||
        !nastty1306_puts("8X8 ASCII")) {
        return false;
    }

    for (uint8_t ascii = ' '; ascii <= '_'; ++ascii) {
        if (!nastty1306_putchar(ascii)) {
            return false;
        }
    }
    return true;
}

void setup(void) {
    drawn = drawDemo();
}

void loop(void) {
    if (!drawn) {
        delay(250);
        drawn = drawDemo();
    }
}
