#ifndef KEYPAD_INPUT_H
#define KEYPAD_INPUT_H

#include <avr/io.h>

void Keypad_Init(void);
uint8_t Keypad_Scan(void);

#endif /* KEYPAD_INPUT_H */
