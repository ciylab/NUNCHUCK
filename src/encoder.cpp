/**
 * @file encoder.cpp
 */
#include <EEPROM.h>
#include "encoder.h"
#include "Display.h"
#include "MyNunchuck.h"

extern MyNunchuck nunchuck;
extern Display oled;

/**
 * @brief Change menu/value.
 */
void handleRotate(int8_t rotation) {
    if(oled.mode == PAGE) {
        if(0 < rotation) {
            nunchuck.param_num = 
                (nunchuck.param_num + 1) % nunchuck.size;
            if(nunchuck.param_num % 2 == 0) {
                oled.newPage();
            }
        } else if (rotation < 0) {
            nunchuck.param_num = 
                (nunchuck.param_num + nunchuck.size - 1) % nunchuck.size;
            if(nunchuck.param_num % 2 == 1) {
                oled.newPage();
            }
        }
        oled.moveCursor();
    } else {
        byte id = nunchuck.param_num;
        parameter *p;
        p = &nunchuck.parameters[id];
        if(0 < rotation && p->value < p->max) {
            p->value++;
        } else if (rotation < 0 && p->min < p->value) {
            p->value--;
        }
        oled.show_value();
    }
}

void handlePress() {
    byte id = 0;
    if(oled.mode == VALUE) {
        id = nunchuck.param_num;
        EEPROM.update(id, nunchuck.parameters[id].value);
        delay(50);
    }
    oled.mode = !oled.mode;
}

void handleLongPress() {
    NVIC_SystemReset();
}

