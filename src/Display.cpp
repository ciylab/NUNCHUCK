/**
 * @file Display.cpp
 */

#include <U8x8lib.h>
#include <Wire.h>
#include "Display.h"
#include "MyNunchuck.h"
#include "my_u8x8_font_7x14_1x2_r.h"

TwoWire Wire2(PB11, PB10);

extern MyNunchuck nunchuck;

char Display::buffer[HEIGHT + 1];
byte Display::charIndex = 0;
byte Display::endPosition = HEIGHT - 1;
bool Display::mode = PAGE;

const char *Display::CV_src[5] = {
    "NONE", "JoyX", "JoyY", "roll", "ptch"
};

const char *Display::NOTES[12] = {
    " C", "C#", " D", "D#", " E", " F", 
    "F#", " G", "G#", " A", "A#", " B"
};

/**
 * @brief Used to setup with Wire2.
 */
uint8_t u8x8_byte_wire2(u8x8_t *u8x8, 
        uint8_t msg, uint8_t arg_int, void *arg_ptr) {
    switch (msg) {
        case U8X8_MSG_BYTE_SEND:
            Wire2.write((uint8_t *)arg_ptr, (int)arg_int);
            break;
        case U8X8_MSG_BYTE_INIT:
            Wire2.begin();
            Wire2.setClock(100000);
            break;
        case U8X8_MSG_BYTE_START_TRANSFER:
            Wire2.beginTransmission(u8x8_GetI2CAddress(u8x8) >> 1);
            break;
        case U8X8_MSG_BYTE_END_TRANSFER:
            Wire2.endTransmission();
            break;
        default:
            return 0;
    }
    return 1;
}

U8X8 u8x8;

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
    u8x8_Setup(u8x8.getU8x8(), 
            u8x8_d_ssd1306_128x32_univision, 
            u8x8_cad_ssd13xx_fast_i2c, 
            u8x8_byte_wire2, 
            u8x8_gpio_and_delay_arduino);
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
            if(top.value == 0) {
                sprintf(buffer, "%10s NONE %10s  %.2s%d", 
                        top.name, 
                        bottom.name, NOTES[bottom.value % 12], 
                        bottom.value / 12);
            } else {
                sprintf(buffer, "%10s %4d %10s  %.2s%d", 
                        top.name, top.value, 
                        bottom.name, NOTES[bottom.value % 12], 
                        bottom.value / 12);
            }
            break;
        case 2:
        case 3:
            if(top.value == 0) {
                sprintf(buffer, "%10s NONE %10s %4d",
                        top.name, 
                        bottom.name, bottom.value);
            } else {
                sprintf(buffer, "%10s %4d %10s %4d",
                        top.name, top.value, 
                        bottom.name, bottom.value);
            }
            break;
        case 4:
            sprintf(buffer, "%10s %4s %10s %4s",
                    top.name, CV_src[top.value], 
                    bottom.name, CV_src[bottom.value]);
            break;
    }
    charIndex = 0;
    endPosition = HEIGHT - 1;
    moveCursor();
}

void Display::show_value() {
    charIndex = 10 + 16 * (nunchuck.param_num % 2);
    endPosition = charIndex + 4;
    newPage();
}
