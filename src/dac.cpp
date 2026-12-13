/**
 * @file dac.cpp
 */
#include <SPI.h>
#include "dac.h"

/**
 * The cv value send to the dac for 4 volts.
 */

void init_dac() {
    pinMode(CS, OUTPUT);
    digitalWrite(CS, HIGH);
    SPI.begin();
    SPI.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));    
}

void writeMCP4922(uint8_t ch, uint16_t value) {
    value &= 0x0FFF; 
    uint16_t commande = 0x3000 | value; 
    if (ch == 1) {
        commande |= 0x8000;
    }
    digitalWrite(CS, LOW);
    SPI.transfer(highByte(commande));
    SPI.transfer(lowByte(commande));
    digitalWrite(CS, HIGH);    
}

