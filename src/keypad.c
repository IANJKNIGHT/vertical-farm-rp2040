// hybrid and master
#include "keypad.h"

// Allocate the actual memory for the variables here
int read_row_unused_alarm_id = 0;
int drive_col_unused_alarm_id = 0;
int col = 0;
char key = '\0';
const char keymap[16] = "DCBA#9630852*741"; // Ensure this matches your layout length

// ... your existing functions (keypad_init_pins, etc.) continue below ...

/********************************************************* */
// Implement the functions below.

void keypad_init_pins()
{
    for (int gpio = 2; gpio < 6; gpio++)
    {
        gpio_init(gpio);
        gpio_set_dir(gpio, GPIO_IN);
        gpio_pull_down(gpio);
    }

    for (int i = 6; i < 10; i++)
    {
        gpio_init(i);
        gpio_set_dir(i, GPIO_OUT);
    }
}

void keypad_init_timer()
{
    uint32_t delay_us_alarm0 = 1 * 1000000;
    drive_col_unused_alarm_id = hardware_alarm_claim_unused(true);
    // Enable the interrupt for our alarm (the timer outputs 4 alarm irqs)
    hw_set_bits(&timer_hw->inte, 1u << drive_col_unused_alarm_id);
    // Set irq handler for alarm irq

    irq_set_exclusive_handler(TIMER_IRQ_0 + drive_col_unused_alarm_id, keypad_drive_column);
    // Enable the alarm irq
    irq_set_enabled(TIMER_IRQ_0 + drive_col_unused_alarm_id, true);
    uint64_t target_alarm0 = timer_hw->timerawl + delay_us_alarm0;
    // Write the lower 32 bits of the target time to the alarm which
    timer_hw->alarm[drive_col_unused_alarm_id] = (uint32_t)target_alarm0;

    uint32_t delay_us_alarm1 = 1.1 * 1000000;
    read_row_unused_alarm_id = hardware_alarm_claim_unused(true);
    // Enable the interrupt for our alarm (the timer outputs 4 alarm irqs)
    hw_set_bits(&timer_hw->inte, 1u << read_row_unused_alarm_id);
    // Set irq handler for alarm irq
    irq_set_exclusive_handler(TIMER_IRQ_0 + read_row_unused_alarm_id, keypad_isr);
    // Enable the alarm irq
    irq_set_enabled(TIMER_IRQ_0 + read_row_unused_alarm_id, true);
    uint64_t target_alarm1 = timer_hw->timerawl + delay_us_alarm1;
    // Write the lower 32 bits of the target time to the alarm which
    timer_hw->alarm[read_row_unused_alarm_id] = (uint32_t)target_alarm1;
}

void keypad_drive_column()
{
    // acknowledge the interrupt for ALARM0 on TIMER0
    // uint32_t result =
    // timer0_hw->intr =
    hw_clear_bits(&timer_hw->intr, 1u << drive_col_unused_alarm_id);
    // set the columns from 6-9
    col++;
    col = (col) % 4;

    int new_col = 6 + col;
    // int new_col_behind = (new_col == 6) ? 9 : new_col - 1;
    uint32_t mask = (1 << new_col);

    // clear completly
    sio_hw->gpio_clr = 15 << 6;
    // // // set the bit of the mask that I think needs to be set
    // sio_hw->gpio_out = mask;
    uint16_t out = sio_hw->gpio_out;
    uint16_t check_on = ((15 << 6) & out);
    sio_hw->gpio_togl = check_on ^ mask;

    // increment up to 3 then go back to 0

    uint32_t delay_us_alarm0 = 25 * 1000;
    uint64_t target_alarm0 = timer_hw->timerawl + delay_us_alarm0;
    timer_hw->alarm[drive_col_unused_alarm_id] = (uint32_t)target_alarm0;
}

uint8_t keypad_read_rows()
{
    uint8_t rows = ((sio_hw->gpio_in & (1 << 5)) | (sio_hw->gpio_in & (1 << 4)) | (sio_hw->gpio_in & (1 << 3)) | (sio_hw->gpio_in & (1 << 2))) >> 2;
    return rows;
}

void ascii_to_bin(int set_bit, char key)
{
    uint16_t bin = set_bit << 8;
    uint16_t bin_val = bin | key;
    key_push(bin_val);
    return;
}

void keypad_isr()
{
    // acknowledge the interrupt for ALARM1 on TIMER0
    hw_clear_bits(&timer_hw->intr, 1u << read_row_unused_alarm_id);

    // Get the current row pin values by calling keypad_read_rows
    uint8_t row = keypad_read_rows();

    // For each of the row pins that are high, indicating that a button is pressed,
    // check if the corresponding bit in state is low

    // If it is low, then we have a new key press.

    for (int i = 2; i <= 5; i++)
    {
        // uint32_t result = gpio_get_irq_event_mask(i);
        int row_pin = i - 2;
        // const char keymap[17] = "DCBA#9630852*741";
        int index = (col * 4) + row_pin;
        key = keymap[index];

        if ((row & (1 << row_pin)) && (state[index] == 0))
        {
            // Uncomment for step 2

            state[index] = 1;
            // Pushes the event into kev
            ascii_to_bin(1, key);
        }
        else if (!(row & (1 << row_pin)) && (state[index] == 1))
        {
            state[index] = 0;

            // Pushes the event into kev
            ascii_to_bin(0, key);
        }
    }
    uint32_t delay_us_alarm0 = 25 * 1000;
    uint64_t target_alarm0 = timer_hw->timerawl + delay_us_alarm0;
    timer_hw->alarm[read_row_unused_alarm_id] = (uint32_t)target_alarm0;
}