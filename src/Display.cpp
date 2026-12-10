/**
 * @file Display.cpp
 */

#include <U8x8lib.h>
#include <Wire.h>
#include "Display.h"
#include "my_u8x8_font_7x14_1x2_r.h"

U8X8_SSD1306_128X32_UNIVISION_HW_I2C u8x8(U8X8_PIN_NONE);

char Display::buffer[height];
byte Display::charIndex = 0;
byte Display::endPosition = height - 1;
byte Display::cursor_num = 0;
byte Display::cursor_pos = 0;

int count = 0;

Display::Display() {
    for (int i = 0; i < height; i++) {
        screen[i] = ' ';
    }
    screen[height - 1] = '\0';
}

void Display::begin() {
    pinMode(OLED_VCC, OUTPUT);
    digitalWrite(OLED_VCC, LOW);
    delay(500);
    digitalWrite(OLED_VCC, HIGH);
    delay(50); 
    Wire.setSDA(PB11);
    Wire.setSCL(PB10);
    u8x8.begin();
    u8x8.setFont(my_u8x8_font_7x14_1x2_r);
    welcome();
}

void Display::putChar(byte position, char c) {
    u8x8.drawGlyph(position % 16, 2 * (position / 16), c);
}

void Display::welcome() {
    sprintf(screen, " WII NUNCHUCK    by CIYLAB %s", VERSION);
    for (int i = 0; i < height - 1; i++) {
        putChar(i, screen[i]);
    }
}

void Display::display() {
    // without buffer : 100ms
    // with buffer : 2ms
    if (endPosition <= charIndex) {
        return;
    }
    while (charIndex < endPosition && 
            screen[charIndex] == buffer[charIndex]) {
        charIndex++;
    }
    putChar(charIndex, buffer[charIndex]);
    screen[charIndex] = buffer[charIndex];
    charIndex++;
}

void Display::moveCursor(byte dest) {
    cursor_num = dest;
    putChar(cursor_pos, ' '); // here
    /*
    cursor_pos = 
        myModules->modules[Modules::current]->parameters[dest].cursor_pos;
    */
    putChar(cursor_pos, CURSOR);
}

void Display::newPage() {
    //sprintf(buffer, myModules->modules[Modules::current]->text);
#ifdef DEBUG
    Serial.println("******************** DISP");
    for(int i = 0; i < height; i++) {
        Serial.print(buffer[i]);
        if((i + 1) % 16 == 0) {
            Serial.println();
        }
    }
#endif
    charIndex = 0;
    endPosition = height - 1;
    moveCursor(0);
}

void Display::show_value(int val) {
    /*
    if(Modules::current == MAIN && 
            (cursor_num == 0    // CONF
             || cursor_num == 1 // PLAY
            )) {
        return;
    }
    */
    char temp[8] = "   ";
    //myModules->modules[Modules::current]->getString(val, temp);
    print_here(temp);
}

void Display::show_name() {
    /*
    parameter p = 
        myModules->modules[Modules::current]->parameters[cursor_num];
    if(Modules::current == PLAY) {
        return;
    }
    print_here(p.name);
    */
}

void Display::print_here(const char *word) {
    charIndex = cursor_pos;
    endPosition = charIndex + 7;
    for (int i = 0; i < 7 && word[i] != '\0'; i++) {
        buffer[charIndex + i] = word[i];
    }
}
