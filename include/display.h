#ifndef DISPLAY_H
#define DISPLAY_H

#include <avr/io.h>

void TWI_Init(void);
void LCD_Init(void);
void LCD_Load_Chars(void);
void LCD_Clear(void);
void Afiseaza_Start(void);
void Afiseaza_Simbol_Mijloc(uint8_t tip);
void Afiseaza(void);

#endif /* DISPLAY_H */
