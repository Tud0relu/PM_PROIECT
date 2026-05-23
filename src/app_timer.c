#include "app_timer.h"
#include "game.h"
#include "config.h"
#include <avr/io.h>
#include <avr/interrupt.h>

void Timer1_Init(void) {
    TCCR1A = 0;
    TCCR1B = (1<<WGM12)|(1<<CS12)|(1<<CS10);
    OCR1A  = 15624;
    TIMSK1 = (1<<OCIE1A);
}

ISR(TIMER1_COMPA_vect) {
    if (!joc_activ) return;
    if (timp_ramas > 0) {
        timp_ramas--;
        update_ecran = 1;
        if (timp_ramas == AVERT_SEC) flag_avertizare = 1;
        if (timp_ramas == 0) { joc_activ = 0; flag_pierdut = 1; }
    }
}
