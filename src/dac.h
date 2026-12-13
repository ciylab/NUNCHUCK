/**
 * @file dac.h
 * @brief dac functions.
 */

#ifndef DAC_H
#define DAC_H
#include "pin.h"

/**
 * @brief SPI output gates.
 */
void init_dac();

/**
 * @brief SPI write function.
 *
 *  Build the 16-bit command word:\n
 *  Bit 15: A/B (0 for MCP4921)\n
 *  Bit 14: Buffered VREF (0 = unbuffered, 1 = buffered)\n
 *  Bit 13: Output Gain (1 = 1x, 0 = 2x)\n
 *  Bit 12: Shutdown control (1 = active operation)\n
 *  Bits 11-0: 12-bit data value\n
 *
 * @param ch channel 0 or 1
 * @param value between 0 and 4095
 */

void writeMCP4922(uint8_t ch, uint16_t value);
#endif
