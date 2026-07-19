#include "read_rpm.h"

void init_read_rpm_pwm()
{
    // 1. Tell the RP2350 that this pin is controlled by the PWM peripheral block, not the GPIO block
    for (int i = 0; i <= FAN_COUNT - 1; i++)
    {
        gpio_set_function(rpm_arr[i], GPIO_FUNC_PWM);
        gpio_pull_up(rpm_arr[i]);

        // Find out which hardware PWM slice is tied to your physical Pin 30
        uint pwm_slice_num = pwm_gpio_to_slice_num(fan_slice_num_arr[i]);
        fan_slice_num_arr[i] = pwm_slice_num;
        // 2. Configure the slice to run as a counter measuring RISING edges
        pwm_config config = pwm_get_default_config();
        pwm_config_set_clkdiv_mode(&config, PWM_DIV_B_RISING); // Count rising edges on the B pin

        pwm_config_set_wrap(&config, 0xFFFF); // Max out the wrap so we can count as many edges as possible before it rolls over
        // Initialize the hardware block with our configuration parameters
        pwm_init(fan_slice_num_arr[i], &config, true);
    }
    return;
}

uint16_t get_raw_pwm_counter_value(int fan_num)
{
    return pwm_get_counter(fan_slice_num_arr[fan_num]);
}