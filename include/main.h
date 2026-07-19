#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pico/stdlib.h"
#include "pwm.h"
#include "read_adc.h"
#include "gpio_mux.h"
// hybrid and master
#include "tft_display.h" // Ensure this is included
// hybrid and master
#include "read_rpm.h"
#include "queue.h"

#define NUM_SAMPLES 1000

// // node only
// #define NUM_MUX_PINS 6
// #define S0 12
// #define S1 13
// #define S2 14
// #define S3 15
// #define TH_ANEM_VFG_0 16
// #define TH_ANEM_VFG_1 17
// int gpioPins[NUM_MUX_PINS] = {S0, S1, S2, S3, TH_ANEM_VFG_0, TH_ANEM_VFG_1};
// // node only

// hybrid only
#define PWM_SAMPLING_4_VFG_MS 20
#define FAN_COUNT 3
#define FAN2_RPM_GPIO 10
#define FAN0_RPM_GPIO 14
#define FAN1_RPM_GPIO 15

// Use 'extern' here so headers don't allocate memory copies
extern int rpm_arr[FAN_COUNT];
extern int fan_gpio_output_arr[FAN_COUNT];
extern int fan_slice_num_arr[3];
// hybrid only

// node and hybrid
#define MASTER_BUFFER_SIZE (NUM_SAMPLES * 2) // 2000 elements total
#define FAN0_SPD_CONTROL_GPIO 11
#define FAN1_SPD_CONTROL_GPIO 12
#define FAN2_SPD_CONTROL_GPIO 13
#define FAN3_SPD_CONTROL_GPIO 14

extern int fan0_duty_cycle;
extern int fan1_duty_cycle;
extern int fan2_duty_cycle;
extern int fan3_duty_cycle;
extern int cached_rpm;

// Double-sized master ping-pong buffers
extern uint16_t master_buffer1[MASTER_BUFFER_SIZE];
extern uint16_t master_buffer2[MASTER_BUFFER_SIZE];
extern volatile bool master_buffer_ready;
extern volatile uint16_t *completed_raw_buffer;

extern uint16_t general_telem[NUM_SAMPLES];
extern uint16_t selected_telem[NUM_SAMPLES];
extern int dma_master_chan;
extern int current_buffer;
// node and hybrid

// hybrid and master
extern int rheostat_duty;
extern uint16_t key_event; 
extern char key_char;   
// hybrid and master

#endif // MAIN_H