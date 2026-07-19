#ifndef KEYPAD_H
#define KEYPAD_H

#include "main.h"

// Tell the compiler these variables exist elsewhere (in keypad.c)
extern int read_row_unused_alarm_id;
extern int drive_col_unused_alarm_id;
extern const char keymap[16];
extern char key;
extern int col;

// Static variables are fine to keep here if they are marked static,
// but it's cleaner to move them to keypad.c if only keypad.c uses them.
static bool state[16];

// Function Prototypes
void keypad_init_pins();
void keypad_init_timer();
void keypad_drive_column();
uint8_t keypad_read_rows();
void ascii_to_bin(int set_bit, char key);
void keypad_isr();

#endif // KEYPAD_H