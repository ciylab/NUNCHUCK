#include <MIDI.h>
MIDI_CREATE_INSTANCE(HardwareSerial, Serial2, MIDI);

void setup() {
    MIDI.begin();
    pinMode(PA3, OUTPUT);
}

void loop() {
    MIDI.sendNoteOn(42, 127, 1);
    digitalWrite(PA3, HIGH);
    delay(500);
    MIDI.sendNoteOff(42, 0, 1);
    digitalWrite(PA3, LOW);
    delay(500); 
}

