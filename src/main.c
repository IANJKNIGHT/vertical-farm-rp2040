// hybrid code// 

#include "main.h"
#include "keypad.h"

// Allocate the actual memory for the fan arrays here once
// hybrid only
int rpm_arr[FAN_COUNT] = {FAN0_RPM_GPIO, FAN1_RPM_GPIO, FAN2_RPM_GPIO};
int fan_gpio_output_arr[FAN_COUNT] = {FAN0_SPD_CONTROL_GPIO, FAN1_SPD_CONTROL_GPIO, FAN2_SPD_CONTROL_GPIO};
int fan_slice_num_arr[3];
// hybrid only

// node and hybrid
int fan0_duty_cycle = 0;
int fan1_duty_cycle = 0;
int fan2_duty_cycle = 0;
int fan3_duty_cycle = 0;
int cached_rpm = 0;

uint16_t master_buffer1[MASTER_BUFFER_SIZE];
uint16_t master_buffer2[MASTER_BUFFER_SIZE];
volatile bool master_buffer_ready = false;
volatile uint16_t *completed_raw_buffer;

uint16_t general_telem[NUM_SAMPLES];
uint16_t selected_telem[NUM_SAMPLES];
int dma_master_chan;
int current_buffer = 1;
// node and hybrid

// hybrid and master
int rheostat_duty = 50;
int saved_rheostat_duty = 50;
bool duty_saved = false;
uint16_t key_event = 0; // Global variable to hold the current key event
char key_char = '\0';   // Global variable to hold the current key character
int press_num = 0;
// hybrid and master

int main()
{
    stdio_init_all();
    sleep_ms(1000); // Wait for serial to initialize

    // hybrid and node
    init_all_system_pwms();
    init_read_rpm_pwm();
    init_adc_combined_freerun();
    start_synchronized_adc_dma();
    gpio_init(16);
    gpio_init(17);
    gpio_set_dir(16, GPIO_OUT); // Set GPIO 16 as output for duty lock indicator
    gpio_set_dir(17, GPIO_OUT); // Set GPIO 17 as output for duty lock indicator
    // hybrid and node

    // hybrid and master
    // --- TFT INITIALIZATION SEQUENCE (CRITICAL!) ---
    keypad_init_pins();
    keypad_init_timer();
    display_init_spi();           // Configure pins & SPI hardware
    tft_reset();                  // Send startup registers & wake screen
    tft_init();                   // Initialize the display
    tft_fill_screen(COLOR_BLACK); // Clear the initial white/noise state
    // -----------------------------------------------

    // Draw static text elements once outside the loop to prevent screen flicker
    tft_print(10, 20, "SYSTEM MONITOR", COLOR_GREEN, COLOR_BLACK, 4);
    tft_print(10, 60, "Duty:", COLOR_WHITE, COLOR_BLACK, 2);
    tft_print(10, 80, "ADC:", COLOR_WHITE, COLOR_BLACK, 2);
    tft_print(10, 100, "RPM:", COLOR_WHITE, COLOR_BLACK, 2);

    printf("System Monitor\n");
    // hybrid and master

    // hybrid and master
    absolute_time_t last_key_press_time = get_absolute_time();
    // hybrid and master

    // hybrid and node
    absolute_time_t next_rpm_sample_time = make_timeout_time_ms(PWM_SAMPLING_4_VFG_MS);
    uint16_t last_edge_count = 0;
    int fan_num = 2;
    // hybrid and node

    for (;;)
    {
        // hybrid and node
        // fan0_duty_cycle = 300;
        // fan1_duty_cycle = 300;
        // fan2_duty_cycle = 500;
        // pwm_set_gpio_level(FAN0_SPD_CONTROL_GPIO, fan0_duty_cycle);
        // pwm_set_gpio_level(FAN1_SPD_CONTROL_GPIO, fan1_duty_cycle);
        // pwm_set_gpio_level(FAN2_SPD_CONTROL_GPIO, fan2_duty_cycle);

        if (master_buffer_ready)
        {
            master_buffer_ready = false;
            uint16_t *raw_data = (uint16_t *)completed_raw_buffer;

            if (raw_data != NULL)
            {
                for (int i = 0; i < NUM_SAMPLES; i++)
                {
                    selected_telem[i] = raw_data[2 * i];
                    general_telem[i] = raw_data[2 * i + 1];
                }
            }
        }

        // Calculate your telemetry value
        rheostat_duty = selected_telem[0] * 100 / 4095;

        // Format the duty cycle value into a string buffer
        char duty_str[32];
        snprintf(duty_str, sizeof(duty_str), "%d%%", rheostat_duty);

        // Format the raw ADC value into a string buffer
        char adc_str[32];
        snprintf(adc_str, sizeof(adc_str), "%d", selected_telem[0]);

        // hybrid and node (using mux)
        if (time_reached(next_rpm_sample_time))
        {
            next_rpm_sample_time = make_timeout_time_ms(PWM_SAMPLING_4_VFG_MS); // Sample every half-second

            uint16_t current_edge_count = pwm_get_counter(fan_slice_num_arr[fan_num]); // Read the current counter value for fan 0

            // Explicitly handle 16-bit register rollover protection math safely
            uint16_t delta_edges = current_edge_count - last_edge_count;
            last_edge_count = current_edge_count;

            // Math: We sampled for 20ms (1/50 of a second).
            // delta_edges * 10 = Edges per second.
            // (Edges per second / 2 pulses per rev) * 60 seconds = RPM
            // Simplified Math: delta_edges * 300
            cached_rpm = delta_edges * (1000 / PWM_SAMPLING_4_VFG_MS) * (60 / 2);
        }
        // hybrid and node (using mux)

        // hybrid and master
        // --- PRINT TO THE TFT SCREEN ---
        // Display the duty cycle
        tft_print(130, 60, duty_str, COLOR_RED, COLOR_BLACK, 2);

        // Display the raw ADC value
        tft_print(130, 80, adc_str, COLOR_BLUE, COLOR_BLACK, 2);

        // Display the cached RPM value
        char rpm_str[32];
        snprintf(rpm_str, sizeof(rpm_str), "%d", cached_rpm);
        tft_print(130, 100, rpm_str, COLOR_WHITE, COLOR_BLACK, 2);
        // hybrid and master

        // hybrid and node
        // Adjust fan speed based on rheostat duty
        if (duty_saved)
        {
            pwm_set_gpio_level(fan_gpio_output_arr[fan_num], saved_rheostat_duty * 999 / 100);
        }
        else
        {
            pwm_set_gpio_level(fan_gpio_output_arr[fan_num], (rheostat_duty * 999) / 100);
        }
        // hybrid and node

        // hybrid and master only
        key_event = key_pop();

        // Lowered from 2,000,000 down to 50,000 µs (50ms debounce window)
        if (key_event != 0 && (absolute_time_diff_us(last_key_press_time, get_absolute_time()) > 50000))
        {

            last_key_press_time = get_absolute_time();
            press_num++;
            if (press_num % 2)
            {
                gpio_put(17, 1);
            }
            else
            {
                gpio_put(17, 0);
            }
            key_char = (char)(key_event & 0xFF);
        }
        // Robust State Machine Logic
        if (key_char == 'A' && !duty_saved)
        {
            saved_rheostat_duty = rheostat_duty;
            duty_saved = true;
            gpio_put(16, 1); // Turn on GPIO 16 to indicate duty is locked
            printf("\n[STATUS] Duty Locked at %d%%\n", saved_rheostat_duty);
        }
        else if (key_char == 'C' && duty_saved)
        {
            duty_saved = false;
            gpio_put(16, 0); // Turn off GPIO 16 to indicate duty is unlocked
            printf("\n[STATUS] Duty Unlocked\n");
        }

        // CONSUME KEY: Clear key_char here so it never sticks around for the next loop!
        key_char = '\0'; 

        fflush(stdout);
        // hybrid and master
        sleep_ms(250);

        // --- PRINT TO THE SERIAL MONITOR ---
        printf("\rDuty: %d%%  |  ADC: %d  |  RPM: %d          ",
               rheostat_duty, selected_telem[0], cached_rpm);

        // Robust State Machine Logic
        fflush(stdout);
        // hybrid and master
        sleep_ms(250);
    }

    return 0;
}
