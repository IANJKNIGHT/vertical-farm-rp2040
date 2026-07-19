#include <stdio.h>
#include <string.h>
#include "hardware/timer.h"
#include "hardware/irq.h"
#include "hardware/adc.h"
#include "hardware/dma.h"
#include "hardware/pwm.h"

extern int rpm_arr[3];
extern int fan_slice_num_arr[3];
#define FAN_COUNT 3

void init_read_rpm_pwm();
uint16_t get_raw_pwm_counter_value(int fan_num);