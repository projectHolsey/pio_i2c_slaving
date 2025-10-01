#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/dma.h"
// Our assembled program:
#include "my_target.pio.h"

#define SAMPLE_PIN 6
#define NUM_SAMPLES 100

uint32_t samplePin = 6;
uint32_t buffer[NUM_SAMPLES];   // store 32-bit samples here

int main() {
    stdio_init_all();
    printf("Loaded the controller..\n");

    PIO pio = pio1;
    
    // Add my_target pio program
    uint offset = pio_add_program(pio, &my_target_program);
    
    // find and get a free state machine on our chosen PIO
    uint sm = pio_claim_unused_sm(pio, true);

    // initiate the target program - contained in the .pio program
    my_target_program_init(pio, sm, offset, samplePin);
    
    int dma_chan = dma_claim_unused_channel(true);
    dma_channel_config dc = dma_channel_get_default_config(dma_chan);
    
    channel_config_set_transfer_data_size(&dc, DMA_SIZE_8);
    channel_config_set_dreq(&dc, pio_get_dreq(pio, sm, false));
    
    dma_channel_configure(
        dma_chan,
        &dc,
        buffer,              // destination
        &pio->rxf[sm],       // source
        NUM_SAMPLES,         // number of transfers
        true                 // start
    );
    
    pio_sm_set_enabled(pio, sm, true);
    // dma_channel_wait_for_finish_blocking(dma_chan);

    while (true) {
        sleep_ms(250);
        printf("loop\n");
        while (pio_interrupt_get(pio, 0) == false) {
            printf("Waiting for interrupt\n");
        }
        // sleep_ms(50);
        if (pio_interrupt_get(pio, 0)) {
            printf("Found an interrupt\n");
            // IRQ0 is set
            pio_interrupt_clear(pio, 0);  // clear it
            sleep_ms(50);
        } else {
            printf("my_bool_true is: %s\n", pio_interrupt_get(pio, 0) ? "true" : "false");
        }
    
        // printf("DMA finished.\n");
        // for (int i = 0; i < 20; i++) {   // just print a few
            // printf("Sample[%d] = 0x%08x\n", i, buffer[i]);
        if (!pio_sm_is_rx_fifo_empty(pio, sm)) {
            uint32_t rx_frame = pio_sm_get(pio, sm);
            // Process the received data (rx_frame) here
            // For example, print it:
            printf("Received from PIO RX FIFO: 0x%08lx\n", rx_frame);
        } else {
            printf("PIO RX FIFO is empty.\n");
        }
        // }
    }

    while (1) tight_loop_contents();
}
