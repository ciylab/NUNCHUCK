/**
 * @class MyNunchuck
 * @brief Group of parameters and functions for nunchuck.
 */

#pragma once
#include <WiiChuck.h>
#include "pin.h"
#define CENTER 512
#define SENSITIVITY 200.0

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
        float smooth_roll;
        float smooth_pitch;
        uint8_t JoyX_value;
        uint8_t JoyY_value;
        uint8_t roll_value;
        uint8_t pitch_value;
        float alpha;
        float gX, gY, gZ;
        float roll, pitch;
    public:
        parameter parameters[10];
        uint8_t param_num;
        uint8_t size;
        MyNunchuck();
        void add(parameter p);
        bool isConnected();
        void init();
        void handle_C();
        void handle_Z();
        void handle_JoyX(byte ch);
        void handle_JoyY(byte ch);
        void handle_Roll(byte ch);
        void handle_Pitch(byte ch);
        void handle_CV(byte ch);
        void handle();
};
