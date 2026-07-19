#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/dma.h"
#include "hardware/pwm.h"

#define NUM_SAMPLES 1000
// hybrid and master
#define MASTER_BUFFER_SIZE (NUM_SAMPLES * 2) // 2000 elements total
#define TELEMETRY_INPUT_GENERAL 27 // node
#define TELEMETRY_INPUT_SPECIFIC 28 // node
extern uint16_t master_buffer1[MASTER_BUFFER_SIZE];
extern uint16_t master_buffer2[MASTER_BUFFER_SIZE];
extern int dma_master_chan;
extern int current_buffer;
extern volatile bool master_buffer_ready;
extern volatile uint16_t *completed_raw_buffer;

void init_adc_combined_freerun();
void start_synchronized_adc_dma();
// hybrid and master
