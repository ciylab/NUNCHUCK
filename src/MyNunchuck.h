/**
 * @class MyNunchuck
 * @brief Group of parameters and functions for nunchuck.
 */

#pragma once
#include <WiiChuck.h>
#include "pin.h"

struct parameter {
    char name[11];    //!<  name to display
    byte value;      //!<  uses when playing
    byte min;        //!<  min value often 0
    byte max;        //!<  max value
};


class MyNunchuck : public Accessory {
   private:
        bool C_pressed;
        bool Z_pressed;
        float smooth_X;
        float smooth_Y;
        uint8_t JoyX_value;
        uint8_t JoyY_value;
        float alpha;
    public:
        parameter parameters[8];
        uint8_t param_num;
        uint8_t size;
        MyNunchuck();
        void add(parameter p);
        void init();
        uint16_t mapCentered(
                uint8_t val, uint8_t min, uint8_t center, uint8_t max);
        void handle_C();
        void handle_Z();
        void handle_JoyX();
        void handle_JoyY();
        void handle();
};
