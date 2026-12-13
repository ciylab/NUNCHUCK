/**
 * @file Display.cpp
 */

#include <U8x8lib.h>
#include <Wire.h>
#include "Display.h"
#include "MyNunchuck.h"
#include "my_u8x8_font_7x14_1x2_r.h"

//U8X8_SSD1306_128X32_UNIVISION_HW_I2C u8x8(U8X8_PIN_NONE);
U8X8_SSD1306_128X32_UNIVISION_SW_I2C u8x8(PB10, PB11, 
        /* reset=*/ U8X8_PIN_NONE);

extern MyNunchuck nunchuck;

char Display::buffer[HEIGHT + 1];
byte Display::charIndex = 0;
byte Display::endPosition = HEIGHT - 1;
bool Display::mode = PAGE;

const char *Display::NOTES[12] = {
    " C", "C#", " D", "D#", " E", " F", 
    "F#", " G", "G#", " A", "A#", " B"
};


int count = 0;

Display::Display() {
    for (int i = 0; i < HEIGHT; i++) {
        screen[i] = ' ';
    }
    screen[HEIGHT - 1] = '\0';
}

void Display::begin() {
    pinMode(OLED_VCC, OUTPUT);
    digitalWrite(OLED_VCC, LOW);
    delay(500);
    digitalWrite(OLED_VCC, HIGH);
    delay(50); 
    u8x8.begin(); 
    u8x8.setFont(my_u8x8_font_7x14_1x2_r);
    welcome();
}

void Display::putChar(byte position, char c) {
    u8x8.drawGlyph(position % 16, 2 * (position / 16), c);
}

void Display::welcome() {
    sprintf(screen, " WII NUNCHUCK    by CIYLAB %s", VERSION);
    for (int i = 0; i < HEIGHT - 1; i++) {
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

void Display::moveCursor() {
    putChar(16 * (nunchuck.param_num % 2), CURSOR);
    putChar(16 * ((nunchuck.param_num + 1) % 2), ' ');
}

void Display::newPage() {
    byte page_num = nunchuck.param_num / 2;
    parameter top = nunchuck.parameters[2 * page_num];
    parameter bottom = nunchuck.parameters[2 * page_num + 1];
    switch(page_num) {
        case 0:
        case 1:
            sprintf(buffer, "%10s %4d %10s  %.2s%d", 
                    top.name, top.value, 
                    bottom.name, NOTES[bottom.value % 12], 
                    bottom.value / 12);
            break;
        case 2:
        case 3:
            sprintf(buffer, "%10s %4d %10s %4d",
                    top.name, top.value, 
                    bottom.name, bottom.value);
            break;
    }
#ifdef DEBUG
    Serial.println("******************** DISP");
    for(int i = 0; i < HEIGHT; i++) {
        Serial.print(buffer[i]);
        if((i + 1) % 16 == 0) {
            Serial.println();
        }
    }
#endif
    charIndex = 0;
    endPosition = HEIGHT - 1;
    moveCursor();
}

void Display::show_value() {
    charIndex = 10 + 16 * (nunchuck.param_num % 2);
    endPosition = charIndex + 4;
    newPage();
}
