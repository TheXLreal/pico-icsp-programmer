#include <hardware/gpio.h>
#include <hardware/spi.h>
#include <pico/binary_info.h>
#include <pico/stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "icsp.hpp"
#include <pico/time.h>

static const char * chipIDs = "PIC18F26J50";

int main() {
    stdio_init_all();
    int sec = 30;
    while (sec) {
        printf("Starting in %d seconds...\n", sec);
        sleep_ms(1000);
        sec--;
    }
    icsp_init(spi0, 20, 19, 18, 16);
    bool init = false;
    while (true) {
        if (!init) {
            printf("Entering LVP mode\n");
            icsp_enter_lvp();
            uint16_t id = icsp_get_device_id();
            uint16_t rev = id & 0x1F;
            if ((id & 0xFFE0) != 0x4C40) {
                printf("Error: Unknown device\n");
                icsp_exit_lvp();
                continue;
            }
            const char * name;
            if ((id & 0xFFE0) == 0x4C40) name = chipIDs;
            else name = "Unknown"; 
            printf("Chip ID: %s rev %c%d (%04x %04x)\n", name, ((rev >> 6) & 0x1F) + 65, rev & 0x1F, id, rev);
            init = true;
        }
    }
}