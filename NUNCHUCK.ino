#include <MIDI.h>
#include <Versatile_RotaryEncoder.h>
#include "src/MyNunchuck.h"
#include "src/encoder.h"
#include "src/Display.h"
#include "src/pin.h"
#include "src/dac.h"

/**
 * Turn to change cursor position/value.
 */
Versatile_RotaryEncoder *vre;
/**
 * Display with empty text.
 */
Display oled;

MIDI_CREATE_INSTANCE(HardwareSerial, Serial2, MIDI);

MyNunchuck nunchuck;

void setup() {
    Serial.begin(9600);
    pin_init();   // init all pins
    delay(500);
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
    pinMode(LED, OUTPUT);
    /*
     * load data from eeprom
     */
    delay(2000);    // to have time to read the welcome page
    digitalWrite(LED, LOW);
    init_dac();
    nunchuck.init();
    oled.newPage(); //
}

/**
 * Main loop :
 *
 * 1. read encoder
 * 2. write display
 * 3. read nunchuck
 */
void loop () {
    vre->ReadEncoder();
    oled.display();
    nunchuck.handle();
}
