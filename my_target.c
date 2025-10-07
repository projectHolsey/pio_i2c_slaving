#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/irq.h"
#include "my_target.pio.h"   // auto-generated header from pioasm

#define PIO_INSTANCE pio0
#define SM_INDEX 0
#define GPIO_SCL 2   // side-set output
#define GPIO_SDA 3   // input pin wired to GPIO2

// IRQ handler
void pio0_irq0_handler() {
    // Clear interrupt flag
    pio_interrupt_clear(PIO_INSTANCE, 0);

    // Drain RX FIFO
    while (!pio_sm_is_rx_fifo_empty(PIO_INSTANCE, SM_INDEX)) {
        uint32_t data = pio_sm_get_blocking(PIO_INSTANCE, SM_INDEX);
        printf("RX: 0x%08x\n", data);
    }

    // Re-trigger the PIO to continue looping
    hw_set_bits(&PIO_INSTANCE->irq, 1u << 0);
}

int main() {
    stdio_init_all();
    printf("PIO input/output loopback test\n");

    // Load PIO program
    uint offset = pio_add_program(PIO_INSTANCE, &my_target_program);

    // Configure GPIOs
    pio_gpio_init(PIO_INSTANCE, GPIO_SCL);
    pio_gpio_init(PIO_INSTANCE, GPIO_SDA);

    // Set directions
    pio_sm_set_consecutive_pindirs(PIO_INSTANCE, SM_INDEX, GPIO_SCL, 1, true);  // side-set output
    pio_sm_set_consecutive_pindirs(PIO_INSTANCE, SM_INDEX, GPIO_SDA, 1, false); // input

    // Create state machine config
    pio_sm_config c = my_target_program_get_default_config(offset);
    sm_config_set_in_pins(&c, GPIO_SDA);
    sm_config_set_sideset_pins(&c, GPIO_SCL);
    sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_NONE);
    sm_config_set_clkdiv(&c, 10.0f);  // Slow for readability

    // Init state machine
    pio_sm_init(PIO_INSTANCE, SM_INDEX, offset, &c);

    // Enable IRQ on PIO0 for IRQ0
    irq_set_exclusive_handler(PIO0_IRQ_0, pio0_irq0_handler);
    irq_set_enabled(PIO0_IRQ_0, true);
    pio_set_irq0_source_enabled(PIO_INSTANCE, pis_interrupt0, true);

    // Start state machine
    pio_sm_set_enabled(PIO_INSTANCE, SM_INDEX, true);

    // Manually trigger first run
    hw_set_bits(&PIO_INSTANCE->irq, 1u << 0);

    // Idle loop
    while (true) {
        sleep_ms(1000);
    }

    return 0;
}
