// #include "main.h"
// #include "tft_display.h" // Ensure this is included

// int main()
// {
//     stdio_init_all();
//     sleep_ms(1000); // Wait for serial to initialize

//     init_all_system_pwms();
//     // init_adc_combined_freerun();

//     // --- TFT INITIALIZATION SEQUENCE (CRITICAL!) ---
//     display_init_spi();           // Configure pins & SPI hardware
//     tft_reset();                  // Send startup registers & wake screen
//     tft_init();                   // Initialize the display
//     tft_fill_screen(COLOR_BLACK); // Clear the initial white/noise state
//     // -----------------------------------------------

//     // Draw static text elements once outside the loop to prevent screen flicker
//     tft_print(10, 20, "SYSTEM MONITOR", COLOR_GREEN, COLOR_BLACK, 2);
//     tft_print(10, 60, "Rheostat Duty:", COLOR_WHITE, COLOR_BLACK, 1);

//     for (;;)
//     {
//         fan0_duty_cycle = 300;
//         fan1_duty_cycle = 300;
//         fan2_duty_cycle = 500;
//         pwm_set_gpio_level(fan0_spd_control_gpio, fan0_duty_cycle);
//         pwm_set_gpio_level(fan1_spd_control_gpio, fan1_duty_cycle);
//         pwm_set_gpio_level(fan2_spd_control_gpio, fan2_duty_cycle);

//         // if (master_buffer_ready)
//         // {
//         //     master_buffer_ready = false;
//         //     uint16_t *raw_data = (uint16_t *)completed_raw_buffer;

//         //     if (raw_data != NULL)
//         //     {
//         //         for (int i = 0; i < NUM_SAMPLES; i++)
//         //         {
//         //             selected_telem[i] = raw_data[2 * i];
//         //             general_telem[i] = raw_data[2 * i + 1];
//         //         }
//         //     }
//         // }

//         // // Calculate your telemetry value
//         // rheostat_duty = selected_telem[0] * 100 / 4095;

//         // // Format the duty cycle value into a string buffer
//         // char value_str[16];
//         // // snprintf(value_str, sizeof(value_str), "%d%%   ", rheostat_duty); // Extra spaces wipe old digits

//         // // --- PRINT TO THE TFT SCREEN ---
//         // // Display the value next to our "Rheostat Duty:" label
//         // tft_print(130, 60, value_str, COLOR_RED, COLOR_BLACK, 1);

//         sleep_ms(250); // Faster refresh rate than 1000ms makes it feel smoother
//     }
//     return 0;
// }