#include "display.h"
#include "game.h"
#include "config.h"
#include <util/delay.h>

#define I2C_ADDR 0x4E
#define LCD_RS 0x01
#define LCD_E  0x04
#define LCD_BL 0x08

void TWI_Start(void) {
    TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
    while (!(TWCR & (1<<TWINT)));
}

void TWI_Stop(void) {
    TWCR = (1<<TWINT)|(1<<TWSTO)|(1<<TWEN);
    while (TWCR & (1<<TWSTO));
}

void TWI_WriteByte(uint8_t data) {
    TWDR = data;
    TWCR = (1<<TWINT)|(1<<TWEN);
    while (!(TWCR & (1<<TWINT)));
}

void PCF_Write(uint8_t data) {
    TWI_Start();
    TWI_WriteByte(I2C_ADDR);
    TWI_WriteByte(data);
    TWI_Stop();
}

void LCD_Pulse(uint8_t data) {
    PCF_Write((data & ~LCD_E) | LCD_BL); _delay_us(1);
    PCF_Write((data |  LCD_E) | LCD_BL); _delay_us(1);
    PCF_Write((data & ~LCD_E) | LCD_BL); _delay_us(50);
}

void LCD_SendNibble(uint8_t nibble, uint8_t rs) {
    LCD_Pulse((nibble & 0xF0) | (rs ? LCD_RS : 0));
}

void LCD_Cmd(uint8_t cmd) {
    LCD_SendNibble(cmd & 0xF0, 0); 
    LCD_SendNibble((cmd << 4) & 0xF0, 0); 
    if (cmd < 4) _delay_ms(2); 
    else _delay_us(50);
}

void LCD_Chr(char c) {
    LCD_SendNibble((uint8_t)c & 0xF0, 1); 
    LCD_SendNibble(((uint8_t)c << 4) & 0xF0, 1); 
    _delay_us(50);
}

void LCD_SetCursor(uint8_t col, uint8_t row) {
    LCD_Cmd(0x80 | ((row == 0) ? col : (0x40 + col)));
}

void LCD_Clear(void) { 
    LCD_Cmd(0x01); 
}

void LCD_DefineChar(uint8_t slot, const uint8_t *data) {
    LCD_Cmd(0x40 | (slot << 3));
    for (uint8_t i = 0; i < 8; i++) LCD_Chr((char)data[i]);
    LCD_Cmd(0x80);
    _delay_ms(2);
}

char Digit_Chr(uint8_t d) {
    if (d == 1) return '-';
    if (d >= 2 && d <= 9) return (char)(d - 2);
    if (d == 0) return 'O'; 
    return ' ';
}

char N_Chr(void) { return 'Z'; }

void TWI_Init(void) {
    PORTC |= (1<<PC4)|(1<<PC5);
    TWSR = 0x00; TWBR = 72;
    TWCR = (1<<TWEN);
}

void LCD_Init(void) {
    _delay_ms(50);
    PCF_Write(LCD_BL); _delay_ms(10);
    LCD_SendNibble(0x30, 0); _delay_ms(5);
    LCD_SendNibble(0x30, 0); _delay_us(150);
    LCD_SendNibble(0x30, 0); _delay_us(50);
    LCD_SendNibble(0x20, 0); _delay_us(50);
    LCD_Cmd(0x28); 
    LCD_Cmd(0x08); 
    LCD_Cmd(0x01); 
    LCD_Cmd(0x06); 
    LCD_Cmd(0x0C); 
}

void LCD_Load_Chars(void) {
    const uint8_t CHAR_2[8] = { 0x12, 0x11, 0x19, 0x15, 0x12, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_3[8] = { 0x11, 0x15, 0x15, 0x15, 0x0A, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_4[8] = { 0x08, 0x0C, 0x0A, 0x1F, 0x08, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_5[8] = { 0x17, 0x15, 0x15, 0x15, 0x09, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_6[8] = { 0x0E, 0x15, 0x15, 0x15, 0x08, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_7[8] = { 0x01, 0x01, 0x19, 0x05, 0x03, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_8[8] = { 0x0A, 0x15, 0x15, 0x15, 0x0A, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_9[8] = { 0x02, 0x15, 0x15, 0x15, 0x0E, 0x00, 0x00, 0x00 };
    
    LCD_DefineChar(0, CHAR_2);
    LCD_DefineChar(1, CHAR_3);
    LCD_DefineChar(2, CHAR_4);
    LCD_DefineChar(3, CHAR_5);
    LCD_DefineChar(4, CHAR_6);
    LCD_DefineChar(5, CHAR_7);
    LCD_DefineChar(6, CHAR_8);
    LCD_DefineChar(7, CHAR_9);
}

void Afiseaza_Start(void) {
    LCD_Clear();
    const uint8_t CHAR_S[8]      = { 0x12, 0x15, 0x15, 0x15, 0x09, 0x00, 0x00, 0x00 };
    const uint8_t CHAR_1_VERT[8] = { 0x00, 0x12, 0x1F, 0x10, 0x00, 0x00, 0x00, 0x00 };
    
    LCD_DefineChar(0, CHAR_S);
    LCD_DefineChar(1, CHAR_1_VERT);
    
    LCD_SetCursor(8, 0); LCD_Chr(0);
    LCD_SetCursor(8, 1); LCD_Chr(1);
}

void Afiseaza_Simbol_Mijloc(uint8_t tip) {
    LCD_Clear();
    LCD_Cmd(0x0C); 
    
    if (tip == 1) {
        const uint8_t TICK[8] = {0x0C, 0x18, 0x0C, 0x06, 0x03, 0x00, 0x00, 0x00};
        LCD_DefineChar(0, TICK);
    } else {
        const uint8_t CROSS[8] = {0x11, 0x0A, 0x04, 0x0A, 0x11, 0x00, 0x00, 0x00};
        LCD_DefineChar(0, CROSS);
    }
    
    LCD_SetCursor(8, 0);  LCD_Chr(0);
    LCD_SetCursor(8, 1);  LCD_Chr(0);
    LCD_SetCursor(7, 0);  LCD_Chr(0);
    LCD_SetCursor(7, 1);  LCD_Chr(0);
}

void Afiseaza(void) {
    if (stare_joc == 2 || stare_joc == 3) return; 

    static uint8_t ultima_stare = 99;
    LCD_Cmd(0x0C); 

    if (stare_joc != ultima_stare) {
        ultima_stare = stare_joc;
        if (stare_joc == 0) {
            Afiseaza_Start();
            return;
        }
        LCD_Clear();
    } else if (stare_joc == 0) {
        return; 
    }

    LCD_SetCursor(15, 0); LCD_Chr(N_Chr());
    LCD_SetCursor(15, 1); LCD_Chr(Digit_Chr(nivel_curent));

    LCD_SetCursor(14, 0); LCD_Chr(' ');
    LCD_SetCursor(14, 1); LCD_Chr(' ');

    uint8_t zeci    = timp_ramas / 10;
    uint8_t unitati = timp_ramas % 10;
    LCD_SetCursor(13, 0); LCD_Chr(Digit_Chr(zeci));
    LCD_SetCursor(13, 1); LCD_Chr(Digit_Chr(unitati));

    LCD_SetCursor(12, 0); LCD_Chr(' ');
    LCD_SetCursor(12, 1); LCD_Chr(' ');

    for (uint8_t p = 0; p < 4; p++) {
        LCD_SetCursor(11 - p, 0); LCD_Chr(Digit_Chr(puzzle[p*2]));
        LCD_SetCursor(11 - p, 1); LCD_Chr(Digit_Chr(puzzle[p*2+1]));
    }

    LCD_SetCursor(7, 0); LCD_Chr(' ');
    LCD_SetCursor(7, 1); LCD_Chr(' ');

    if (timp_ramas <= AVERT_SEC) {
        LCD_SetCursor(6, 0); LCD_Chr('_');
        LCD_SetCursor(6, 1); LCD_Chr('_');
        LCD_SetCursor(5, 0); LCD_Chr('.');
        LCD_SetCursor(5, 1); LCD_Chr('.');
    } else {
        LCD_SetCursor(6, 0); LCD_Chr(' ');
        LCD_SetCursor(6, 1); LCD_Chr(' ');
        LCD_SetCursor(5, 0); LCD_Chr(' ');
        LCD_SetCursor(5, 1); LCD_Chr(' ');
    }
    
    if (joc_activ) {
        uint8_t p = cursor_pos / 2;
        uint8_t row = cursor_pos % 2;
        LCD_SetCursor(11 - p, row);
        LCD_Cmd(0x0F); 
    }
}
