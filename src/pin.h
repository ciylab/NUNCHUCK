/**
 * @file pin.h
 * @brief pins definition
 */

#ifndef PIN_H
#define PIN_H
#include <Arduino.h>

#define CS        PA4    //!< dual DAC.
#define GATE_1    PB12
#define GATE_2    PB13
#define CLK       PC14
#define DT        PA0
#define SW        PA1
#define LED       PA3
#define OLED_SCL  PB10
#define OLED_SDA  PB11
#define OLED_VCC  PB1
#define SCL       PB6
#define SDA       PB7

/**
 * @brief Gates (leds) list. 
 *
 * @remark Sort from left to right.
 */
const byte gates[4] = {GATE_1, GATE_2, LED, OLED_VCC};

/**
 * @brief 5 output set HIGH by default and input pull up for encoders.
 *
 * @remark NPN switching output 
 */
void pin_init();

#endif
