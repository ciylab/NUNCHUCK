#include <MIDI.h>
#include <Versatile_RotaryEncoder.h>
#include "src/encoder.h"
#include "src/Display.h"
#include "src/pin.h"

/**
 * Turn to change cursor position/value.
 */
Versatile_RotaryEncoder *vre;
/**
 * Display with empty text.
 */
Display oled;

MIDI_CREATE_INSTANCE(HardwareSerial, Serial2, MIDI);

void setup() {
#ifdef DEBUG
    Serial.begin(9600);
#endif
    pin_init();   // init all pins
    oled.begin(); // font and welcome page
    /*
     * encoder
     */
    vre = new Versatile_RotaryEncoder(CLK, DT, SW);
    vre->setHandleRotate(handleRotate);
    vre->setHandlePress(handlePress);
    vre->setHandleLongPress(handleLongPress);
    /*
     * Midi part.
     */
    MIDI.begin();
    /*
     * load data from eeprom
     */
    delay(2000);    // to have time to read the welcome page
    digitalWrite(LED, LOW);
    //oled.newPage(); //
}

/**
 * Main loop :
 *
 * 1. read encoder
 * 2. write display
 */
void loop () {
    vre->ReadEncoder();
    //oled.display();
}
