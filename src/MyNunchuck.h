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
    char name[11];   //!<  name to display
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
    public:
        parameter parameters[14];
        uint8_t param_num;
        uint8_t size;
        MyNunchuck();
        /**
         * @brief A parameter is on the sceen.
         *
         * Each screen page have 2 parameters.
         */
        void add(parameter p);
        /**
         * @brief Need a connected wii nunchuck to run.
         */
        bool isConnected();
        void init();
        void handle_C();
        void handle_Z();
        void handle_JoyX();
        void handle_JoyY();
        void handle_Roll();
        void handle_Pitch();
        /**
         * @brief Each loop listen to nunchuck.
         */
        void handle();
};
