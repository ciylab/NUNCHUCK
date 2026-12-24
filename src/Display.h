/**
 * @class Display
 * @brief Group of parameters and functions for oled screen.
 *
 * For real time midi, cv and gate we choose to write at most one 
 * character by loop.
 */
 

#ifndef DISPLAY_H
#define DISPLAY_H
#include <Arduino.h>
#include "pin.h"

/**
 * @brief The char number of filled triangle in my font.
 */
#define CURSOR 127

/**
 * @brief Number of vertical pixels.
 */
#define HEIGHT 32

/**
 * @brief Two mode PAGE/VALUE.
 */
#define PAGE 0
#define VALUE 1

class Display {
    public:
        static const char *CV_src[5];
        /**
         * the cv source (joystick, roll,...).
         */
        static const char *NOTES[12];
        /**
         * the selected parameter.
         */
        static byte param_num;
        /**
         * char are wrote one by one.
         */
        static char buffer[HEIGHT + 1];
        /**
         * what we can see.
         */
        char screen[HEIGHT];
        /**
         * current position on screen
         */
        static byte charIndex;
        /**
         * the last position to write
         */ 
        static byte endPosition;
        /**
         * @brief TEXT_SIZE spaces.
         */
        Display();
        /**
         * mode page or value.
         */
        static bool mode;
        /**
         * @brief u8x8, font and welcome
         */
        void begin();
        /**
         * write one char
         *
         * @param position from 0 to HEIGHT - 1
         * @param c the char
         */
        void static putChar(byte position, char c);
        /**
         * By CIYLab and version.
         */
        void welcome();
        /**
         * @brief the main function to write text char by char.
         */
        void display();
        /**
         * @brief change line top/down
         */
        void static moveCursor();
        /**
         * @brief To prepare buffer for next page or new value.
         */
        void static newPage();
        /**
         * @brief Use to show the parameter value.
         *
         * Build a new page but change only the string of value.
         */
        void static show_value();
};

#endif
