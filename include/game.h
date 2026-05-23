#ifndef GAME_H
#define GAME_H

#include <avr/io.h>
#include "config.h"

extern volatile uint16_t timp_ramas;
extern volatile uint8_t  update_ecran;
extern volatile uint8_t  joc_activ;
extern volatile uint8_t  stare_joc; 
extern volatile uint8_t  nivel_curent;
extern volatile uint8_t  flag_avertizare;
extern volatile uint8_t  flag_pierdut;
extern volatile uint8_t  flag_castigat;

extern uint8_t puzzle[8]; 
extern uint8_t cursor_pos; 

extern const uint8_t nivele[NR_NIVELE][8];

uint8_t Verifica_Castig(void);
void Muta_Cursor(uint8_t dir);
void Schimba_Cifra(uint8_t dir);
void Incarca_Nivel(uint8_t nivel);
void Porneste_Joc(void);

#endif /* GAME_H */
