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
    this->smooth_roll = 2048;
    this->smooth_pitch = 2048;
    this->JoyX_value = 64;
    this->JoyY_value = 64;
    this->roll_value = 64;
    this->pitch_value = 64;
    this->alpha = 0.15;
    this->size = 0;
    this->param_num = 0;
    this->add(parameter{"C channel",  1, 1,  16});
    this->add(parameter{"C pitch  ", 24, 0,  90});
    this->add(parameter{"Z channel",  1, 1,  16});
    this->add(parameter{"Z pitch  ", 48, 0,  90});
    this->add(parameter{"X channel",  1, 1,  16});
    this->add(parameter{"X #CC    ",  7, 1, 127}); // volume
    this->add(parameter{"Y channel",  1, 1,  16});
    this->add(parameter{"Y #CC    ",  8, 1, 127}); // balance
    this->add(parameter{"CV1 OUT  ",  1, 0,   4});
    this->add(parameter{"CV2 OUT  ",  2, 0,   4});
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

void MyNunchuck::handle_JoyX(byte ch) {
    uint16_t value = map(this->getJoyX(), 28, 224, 0, 4095);
    smooth_X = alpha * value + (1.0f - alpha) * smooth_X;
    writeMCP4922(ch, (uint16_t) smooth_X);
    value = map(this->getJoyX(), 28, 224, 0, 127);
    if(value != JoyX_value) {
        MIDI.sendControlChange(parameters[5].value, value, 
                parameters[4].value);
        JoyX_value = value;
    }
}

void MyNunchuck::handle_JoyY(byte ch) {
    uint16_t value = map(this->getJoyY(), 31, 224, 0, 4095);
    smooth_Y = alpha * value + (1.0f - alpha) * smooth_Y;
    writeMCP4922(ch, (uint16_t) smooth_Y);
    value = map(this->getJoyY(), 31, 224, 0, 127);
    if(value != JoyY_value) {
        MIDI.sendControlChange(parameters[7].value, value, 
                parameters[6].value);
        JoyY_value = value;
    }
}

void MyNunchuck::handle_Roll(byte ch) {
    gX = (this->getAccelX() - CENTER) / SENSITIVITY;
    gZ = (this->getAccelZ() - CENTER) / SENSITIVITY;
    roll = atan2(gX, gZ) * 180.0 / PI;
    uint16_t value = map(this->roll, -180, 180, 0, 4095);
    smooth_roll = alpha * value + (1.0f - alpha) * smooth_roll;
    writeMCP4922(ch, (uint16_t) smooth_roll);
    value = map(this->roll, -180, 180, 0, 127);
    if(value != roll_value) {
        MIDI.sendControlChange(parameters[7].value, value, 
                parameters[6].value);
        roll_value = value;
    }
}

void MyNunchuck::handle_Pitch(byte ch) {
    gX = (this->getAccelX() - CENTER) / SENSITIVITY;
    gY = (this->getAccelY() - CENTER) / SENSITIVITY;
    gZ = (this->getAccelZ() - CENTER) / SENSITIVITY;
    pitch = atan2(gY, sqrt(gX * gX + gZ * gZ)) * 180.0 / PI;    
    uint16_t value = map(this->pitch, -90, 90, 0, 4095);
    smooth_pitch = alpha * value + (1.0f - alpha) * smooth_pitch;
    writeMCP4922(ch, (uint16_t) smooth_pitch);
    value = map(this->pitch, -90, 90, 0, 127);
    if(value != pitch_value) {
        MIDI.sendControlChange(parameters[7].value, value, 
                parameters[6].value);
        pitch_value = value;
    }
}

void MyNunchuck::handle_CV(byte ch) {
    int index = parameters[8].value;
    if(ch == 1) {
        index = parameters[9].value;
    }
    void (MyNunchuck::*calls[5])(byte ch) = {
        nullptr, 
        &MyNunchuck::handle_JoyX, 
        &MyNunchuck::handle_JoyY,
        &MyNunchuck::handle_Roll, 
        &MyNunchuck::handle_Pitch};
    if (calls[index] != nullptr) {
        (this->*calls[index])(ch);
    }
}

void MyNunchuck::handle() {
    this->readData();
    this->handle_C();
    this->handle_Z();
    this->handle_CV(0);
    this->handle_CV(1);
}
    
