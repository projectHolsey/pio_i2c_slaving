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

    PIO pio = pio1;
    
    // Add my_target pio program
    uint offset = pio_add_program(pio, &my_target_program);
    
    // find and get a free state machine on our chosen PIO
    uint sm = pio_claim_unused_sm(pio, true);

    // initiate the target program - contained in the .pio program
    my_target_program_init(pio, sm, offset, PICO_DEFAULT_LED_PIN);

    while (true) {
        // Write bit 1 to the state machine on put chosen PIO
        pio_sm_put_blocking(pio, sm, 1);
        sleep_ms(500);
        
        pio_sm_put_blocking(pio, sm, 0);
        sleep_ms(500);
    }
}