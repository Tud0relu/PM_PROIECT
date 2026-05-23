#include "keypad_input.h"
#include <util/delay.h>

void Keypad_Init(void) {
    DDRD  |=  (1<<PD4)|(1<<PD5)|(1<<PD6)|(1<<PD7);
    PORTD |=  (1<<PD4)|(1<<PD5)|(1<<PD6)|(1<<PD7);
    DDRB  &= ~((1<<PB0)|(1<<PB1));
    PORTB |=   (1<<PB0)|(1<<PB1);
    DDRC  &= ~((1<<PC0)|(1<<PC1));
    PORTC |=   (1<<PC0)|(1<<PC1);
}

uint8_t Keypad_Scan(void) {
    uint8_t rows[] = {PD4,PD5,PD6,PD7};
    for (uint8_t r = 0; r < 4; r++) {
        PORTD |=  (1<<PD4)|(1<<PD5)|(1<<PD6)|(1<<PD7);
        PORTD &= ~(1<<rows[r]);
        _delay_us(10);
        if (!(PINB & (1<<PB0))) { PORTD |= (1<<rows[r]); return (r*4)+1; }
        if (!(PINB & (1<<PB1))) { PORTD |= (1<<rows[r]); return (r*4)+2; }
        if (!(PINC & (1<<PC1))) { PORTD |= (1<<rows[r]); return (r*4)+3; }
        if (!(PINC & (1<<PC0))) { PORTD |= (1<<rows[r]); return (r*4)+4; }
        PORTD |= (1<<rows[r]);
    }
    return 0;
}
