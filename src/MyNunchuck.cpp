/**
 * @file MyNunchuck.cpp
 */
#include <MIDI.h>
#include <EEPROM.h>
#include "MyNunchuck.h"
#include "dac.h"

using namespace MIDI_NAMESPACE;
extern MidiInterface<SerialMIDI<HardwareSerial>> MIDI; /**<interface MIDI*/

MyNunchuck::MyNunchuck() {
    this->C_pressed = false;
    this->Z_pressed = false;
    this->smooth_X = 2048;
    this->smooth_Y = 2048;
    this->JoyX_value = 64;
    this->JoyY_value = 64;
    this->alpha = 0.15;
    this->size = 0;
    this->param_num = 0;
    this->add(parameter{"C channel",  1, 1, 16});
    this->add(parameter{"C pitch  ", 24, 0, 90});
    this->add(parameter{"Z channel",  1, 1, 16});
    this->add(parameter{"Z pitch  ", 48, 0, 90});
    this->add(parameter{"X channel",  1, 1, 16});
    this->add(parameter{"X #CC    ",  7, 1, 127}); // volume
    this->add(parameter{"Y channel",  1, 1, 16});
    this->add(parameter{"Y #CC    ",  8, 1, 127}); // balance
}

void MyNunchuck::add(parameter p) {
    parameters[size] = p;
    size++;
}

bool MyNunchuck::isConnected() {
    Wire.begin();Wire.beginTransmission(0x52);
    return Wire.endTransmission() == 0;
}

void MyNunchuck::init() {
    byte readByte;
    Wire.setSDA(PB7);
    Wire.setSCL(PB6);
    while(!isConnected()) {
    }
    this->begin();
    this->type = NUNCHUCK;
    for(int i = 0; i < size; i++) {
        readByte = EEPROM.read(i);
        if(parameters[i].min <= readByte &&
                readByte <= parameters[i].max) {
            parameters[i].value = EEPROM.read(i);
        }
    }
}

void MyNunchuck::handle_C() {
    if(this->values[11] == 255 && C_pressed == false) {
        C_pressed = true;
        digitalWrite(LED, HIGH);
        digitalWrite(GATE_2, HIGH);
        MIDI.sendNoteOn(parameters[1].value, 127, parameters[0].value);
    } else if(this->values[11] == 0 && C_pressed == true) {
        C_pressed = false;
        digitalWrite(LED, LOW);
        digitalWrite(GATE_2, LOW);
        MIDI.sendNoteOff(parameters[1].value, 0, parameters[0].value);
    }
}

void MyNunchuck::handle_Z() {
    if(this->values[10] == 255 && Z_pressed == false) {
        Z_pressed = true;
        digitalWrite(LED, HIGH);
        digitalWrite(GATE_1, HIGH);
        MIDI.sendNoteOn(parameters[3].value, 127, parameters[2].value);
    } else if(this->values[10] == 0 && Z_pressed == true) {
        Z_pressed = false;
        digitalWrite(LED, LOW);
        digitalWrite(GATE_1, LOW);
        MIDI.sendNoteOff(parameters[3].value, 0, parameters[2].value);
    }
}

void MyNunchuck::handle_JoyX() {
    uint16_t value = map(this->values[0], 25, 230, 0, 4095);
    smooth_X = alpha * value + (1.0f - alpha) * smooth_X;
    writeMCP4922(0, (uint16_t) smooth_X);
    value = map(this->values[0], 25, 230, 0, 127);
    if(value != JoyX_value) {
        MIDI.sendControlChange(parameters[5].value, value, 
                parameters[4].value);
        JoyX_value = value;
    }
}

void MyNunchuck::handle_JoyY() {
    uint16_t value = map(this->values[1], 25, 230, 0, 4095);
    smooth_Y = alpha * value + (1.0f - alpha) * smooth_Y;
    writeMCP4922(1, (uint16_t) smooth_Y);
    value = map(this->values[1], 25, 230, 0, 127);
    if(value != JoyY_value) {
        MIDI.sendControlChange(parameters[7].value, value, 
                parameters[6].value);
        JoyY_value = value;
    }
}

void MyNunchuck::handle() {
    this->readData();
    this->handle_C();
    this->handle_Z();
    this->handle_JoyX();
    this->handle_JoyY();
}
    
