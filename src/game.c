#include "game.h"
#include "display.h"
#include "feedback.h"
#include <avr/interrupt.h>

volatile uint16_t timp_ramas      = TIMP_NIVEL;
volatile uint8_t  update_ecran    = 1;
volatile uint8_t  joc_activ       = 0;
volatile uint8_t  stare_joc       = 0; 
volatile uint8_t  nivel_curent    = 1;
volatile uint8_t  flag_avertizare = 0;
volatile uint8_t  flag_pierdut    = 0;
volatile uint8_t  flag_castigat   = 0;

uint8_t puzzle[8]; 
uint8_t cursor_pos = 0; 

const uint8_t nivele[NR_NIVELE][8] = {
    {1, 2, 3, 4, 5, 6, 8, 7}, 
    {2, 1, 4, 3, 6, 5, 8, 7}, 
    {8, 7, 6, 5, 4, 3, 2, 1}  
};

uint8_t Verifica_Castig(void) {
    for (uint8_t i = 0; i < 8; i++) if (puzzle[i] != i+1) return 0;
    return 1;
}

void Muta_Cursor(uint8_t dir) {
    if (!joc_activ) return;
    if (dir == 0 && cursor_pos >= 2) cursor_pos -= 2;
    else if (dir == 1 && cursor_pos <= 5) cursor_pos += 2;
    else if (dir == 2) { if (cursor_pos % 2 == 0) cursor_pos += 1; else cursor_pos -= 1; }
    update_ecran = 1;
    Sunet_Mutare(); 
}

void Schimba_Cifra(uint8_t dir) {
    if (!joc_activ) return;
    uint8_t tinta = 255;
    if (dir == 0 && cursor_pos >= 2) tinta = cursor_pos - 2;
    else if (dir == 1 && cursor_pos <= 5) tinta = cursor_pos + 2;
    else if (dir == 2) { if (cursor_pos % 2 == 0) tinta = cursor_pos + 1; else tinta = cursor_pos - 1; }
    
    if (tinta != 255) {
        uint8_t temp = puzzle[cursor_pos];
        puzzle[cursor_pos] = puzzle[tinta];
        puzzle[tinta] = temp;
        cursor_pos = tinta; 
        update_ecran = 1; 
        Sunet_Mutare();
        if (Verifica_Castig()) { joc_activ=0; flag_castigat=1; update_ecran=1; }
    }
}

void Incarca_Nivel(uint8_t nivel) {
    uint8_t idx = (nivel-1) % NR_NIVELE;
    for (uint8_t i = 0; i < 8; i++) puzzle[i] = nivele[idx][i];
    cursor_pos = 0;
}

void Porneste_Joc(void) {
    cli();
    timp_ramas=TIMP_NIVEL; flag_avertizare=0;
    flag_pierdut=0; flag_castigat=0;
    stare_joc=1; joc_activ=1; TCNT1=0;
    sei();
    
    LCD_Load_Chars();
    Afiseaza();
    update_ecran=0; 
    
    LED_Off(); Sunet_Start();
}
