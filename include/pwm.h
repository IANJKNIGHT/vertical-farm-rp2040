#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/irq.h"
#include "hardware/adc.h"
#include "hardware/dma.h"
#include "hardware/pwm.h"
#include <hardware/pwm.h>

#define NUM_SAMPLES 1000
#define FAN0_SPD_CONTROL_GPIO 11
#define FAN1_SPD_CONTROL_GPIO 12
#define FAN2_SPD_CONTROL_GPIO 13

extern uint16_t adc_fan_speed_control[NUM_SAMPLES];
extern int current_buffer;
extern int duty_cycle;

extern int servo_duty_cycle;

void init_all_system_pwms();