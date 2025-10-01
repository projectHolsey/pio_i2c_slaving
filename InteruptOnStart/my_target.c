#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/pio.h"
// Our assembled program:
#include "my_target.pio.h"

#if !defined HELLO_PIO_LED_PIN && defined PICO_DEFAULT_LED_PIN
#define HELLO_PIO_LED_PIN PICO_DEFAULT_LED_PIN
#endif

const uint sda_pin = 6;
const uint scl_pin = 7;

int main() {
    stdio_init_all();

    // Add my_target pio program
    uint offset = pio_add_program(pio1, &my_target_program);
    
    // find and get a free state machine on our chosen PIO
    uint sm = pio_claim_unused_sm(pio1, true);

    // initiate the target program - contained in the .pio program
    my_target_program_init(pio1, sm, offset, sda_pin);

    printf("Initiating the target\n");

    while (true) {
        if (pio_interrupt_get(pio1, 0)) {
            printf("Found a start condition\n");
            // IRQ0 is set
            pio_interrupt_clear(pio1, 0);  // clear it
        }
    }
}