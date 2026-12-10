/**
 * @file encoder.h
 * @brief General handle functions
 * 
 * @see NUNCHUCK.ino
 */

#ifndef ENCODER_H
#define ENCODER_H
#include <Arduino.h>

/**
 * @brief To change menu/value.
 *
 */
void handleRotate(int8_t rotation);
/**
 * @brief To validate new value.
 */
void handlePress();
/**
 * @brief Reboot.
 */
void handleLongPress();
#endif
