#include "feedback.h"
#include <avr/io.h>
#include <util/delay.h>

void Hardware_Init(void) {
    DDRB  |=  (1<<PB2)|(1<<PB3)|(1<<PB4);
    PORTB &= ~((1<<PB2)|(1<<PB3)|(1<<PB4));
}

void LED_Off(void)        { PORTB &= ~((1<<PB3)|(1<<PB4)); }
void LED_Rosu(void)       { PORTB |=  (1<<PB3); PORTB &= ~(1<<PB4); }
void LED_Verde(void)      { PORTB &= ~(1<<PB3); PORTB |=  (1<<PB4); }
void LED_Portocaliu(void) { PORTB |=  (1<<PB3)|(1<<PB4); }
void Buzzer_On(void)      { PORTB |=  (1<<PB2); }
void Buzzer_Off(void)     { PORTB &= ~(1<<PB2); }

void Sunet_Start(void) {
    for (uint8_t i = 0; i < 2; i++) {
        LED_Portocaliu(); Buzzer_On(); _delay_ms(200);
        Buzzer_Off(); LED_Off(); _delay_ms(100);
    }
}

void Sunet_Mutare(void) { Buzzer_On(); _delay_ms(30); Buzzer_Off(); }

void Sunet_Avertizare(void) {
    for (uint8_t i = 0; i < 3; i++) {
        LED_Portocaliu(); Buzzer_On(); _delay_ms(100);
        Buzzer_Off(); LED_Off(); _delay_ms(50);
    }
}

void Sunet_Pierdut(void) {
    for (uint8_t i = 0; i < 3; i++) {
        LED_Rosu(); Buzzer_On(); _delay_ms(400);
        Buzzer_Off(); _delay_ms(100);
    }
    LED_Rosu();
}

void Sunet_Castig(void) {
    uint16_t durate[] = {100,100,150,400};
    for (uint8_t i = 0; i < 4; i++) {
        LED_Verde(); Buzzer_On();
        for (uint16_t t = 0; t < durate[i]; t++) _delay_ms(1);
        Buzzer_Off(); _delay_ms(80);
    }
    LED_Verde();
}
