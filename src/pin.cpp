/**
 * @file pin.cpp
 */

#include "pin.h"

void pin_init() {
    pinMode(CLK, INPUT_PULLUP);
    pinMode(DT, INPUT_PULLUP);
    pinMode(SW, INPUT_PULLUP);
    for(int i = 0; i < 4; i++) {
        pinMode(gates[i], OUTPUT);
        digitalWrite(gates[i], LOW);
    }
}

