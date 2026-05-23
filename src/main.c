#include "config.h"
#include "game.h"
#include "display.h"
#include "feedback.h"
#include "app_timer.h"
#include "keypad_input.h"

#include <avr/interrupt.h>
#include <util/delay.h>

int main(void) {
    Hardware_Init();
    TWI_Init();
    _delay_ms(300);
    LCD_Init();
    Keypad_Init();
    Timer1_Init();
    sei();

    stare_joc = 0;
    update_ecran = 1;
    nivel_curent = 1;

    uint8_t buton_anterior = 0;

    while (1) {
        if (update_ecran) { 
            update_ecran = 0; 
            Afiseaza(); 
        }

        if (flag_avertizare) {
            flag_avertizare = 0;
            Sunet_Avertizare();
            update_ecran = 1;
        }
        
        if (flag_castigat) {
            flag_castigat = 0;
            stare_joc = 2;
            Afiseaza_Simbol_Mijloc(1);
            Sunet_Castig();
            _delay_ms(3000); 
            
            nivel_curent++;
            if (nivel_curent > NR_NIVELE) nivel_curent = 1;
            Incarca_Nivel(nivel_curent);
            Porneste_Joc();
        }
        
        if (flag_pierdut) {
            flag_pierdut = 0;
            stare_joc = 3;
            Afiseaza_Simbol_Mijloc(0);
            Sunet_Pierdut();
            _delay_ms(3000); 
            
            stare_joc = 0; 
            update_ecran = 1;
        }

        uint8_t buton = Keypad_Scan();
        if (buton != 0 && buton != buton_anterior) {
            if (buton == 1) {
                if (stare_joc == 0) {
                    Incarca_Nivel(nivel_curent);
                    Porneste_Joc();
                }
            }
            else if (joc_activ) {
                if      (buton == 2)  Muta_Cursor(0); 
                else if (buton == 10) Muta_Cursor(1); 
                else if (buton == 5 || buton == 7)  Muta_Cursor(2); 
                
                else if (buton == 6)  Schimba_Cifra(0); 
                else if (buton == 14) Schimba_Cifra(1); 
                else if (buton == 9 || buton == 11) Schimba_Cifra(2); 
            }
        }
        buton_anterior = buton;
        _delay_ms(50);
    }
    return 0;
}
