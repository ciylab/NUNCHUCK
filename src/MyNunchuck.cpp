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
    this->add(parameter{"C channel",  1, 0,  16});
    this->add(parameter{"C pitch  ", 24, 0,  90});
    this->add(parameter{"Z channel",  1, 0,  16});
    this->add(parameter{"Z pitch  ", 48, 0,  90});
    this->add(parameter{"JoyX  chn",  1, 0,  16});
    this->add(parameter{"JoyX  #CC",  7, 1, 127}); // volume
    this->add(parameter{"JoyY  chn",  1, 0,  16});
    this->add(parameter{"JoyY  #CC",  8, 1, 127}); // balance
    this->add(parameter{"Roll  chn",  1, 0,  16});
    this->add(parameter{"Roll  #CC",  0, 1, 127}); // none
    this->add(parameter{"Pitch chn",  1, 0,  16});
    this->add(parameter{"Pitch #CC",  0, 1, 127}); // 
    this->add(parameter{"CV1   src",  1, 0,   4});
    this->add(parameter{"CV2   src",  2, 0,   4});
}

void MyNunchuck::add(parameter p) {
    parameters[size] = p;
    size++;
}

bool MyNunchuck::isConnected() {
    Wire.begin();
    Wire.beginTransmission(0x52);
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
    EEPROM.begin();
    for(int i = 0; i < size; i++) {
        readByte = EEPROM.read(i);
        if(parameters[i].min <= readByte &&
                readByte <= parameters[i].max) {
            parameters[i].value = EEPROM.read(i);
        } else {
            parameters[i].value = parameters[i].min; 
        } 
    }
}

void MyNunchuck::handle_C() {
    if(this->values[11] == 255 && C_pressed == false) {
        C_pressed = true;
        digitalWrite(LED, HIGH);
        digitalWrite(GATE_2, HIGH);
        if(parameters[0].value != 0) {
            MIDI.sendNoteOn(parameters[1].value, 127, parameters[0].value);
        }
    } else if(this->values[11] == 0 && C_pressed == true) {
        C_pressed = false;
        digitalWrite(LED, LOW);
        digitalWrite(GATE_2, LOW);
        if(parameters[0].value != 0) {
            MIDI.sendNoteOff(parameters[1].value, 0, parameters[0].value);
        }
    }
}

void MyNunchuck::handle_Z() {
    if(this->values[10] == 255 && Z_pressed == false) {
        Z_pressed = true;
        digitalWrite(LED, HIGH);
        digitalWrite(GATE_1, HIGH);
        if(parameters[2].value != 0) {
            MIDI.sendNoteOn(parameters[3].value, 127, parameters[2].value);
        }
    } else if(this->values[10] == 0 && Z_pressed == true) {
        Z_pressed = false;
        digitalWrite(LED, LOW);
        digitalWrite(GATE_1, LOW);
        if(parameters[2].value != 0) {
            MIDI.sendNoteOff(parameters[3].value, 0, parameters[2].value);
        }
    }
}

void MyNunchuck::handle_JoyX() {
    uint16_t value;
    // analog part
    value = map(this->getJoyX(), 28, 224, 0, 4095);
    smooth_X = alpha * value + (1.0f - alpha) * smooth_X;
    if(parameters[12].value == 1) {
        writeMCP4922(0, (uint16_t) smooth_X);
    }
    if(parameters[13].value == 1) {
        writeMCP4922(1, (uint16_t) smooth_X);
    }
    // midi part
    value = map(this->getJoyX(), 28, 224, 0, 127);
    if(value != JoyX_value && parameters[4].value != 0) {
        MIDI.sendControlChange(parameters[5].value, value, 
                parameters[4].value);
        JoyX_value = value;
    }
}

void MyNunchuck::handle_JoyY() {
    uint16_t value;
    value = map(this->getJoyY(), 31, 224, 0, 4095);
    smooth_Y = alpha * value + (1.0f - alpha) * smooth_Y;
    if(parameters[12].value == 2) {
        writeMCP4922(0, (uint16_t) smooth_Y);
    }
    if(parameters[13].value == 2) {
        writeMCP4922(1, (uint16_t) smooth_Y);
    }
    value = map(this->getJoyY(), 31, 224, 0, 127);
    if(value != JoyY_value && parameters[6].value != 0) {
        MIDI.sendControlChange(parameters[7].value, value, 
                parameters[6].value);
        JoyY_value = value;
    }
}

void MyNunchuck::handle_Roll() {
    gX = (this->getAccelX() - CENTER) / SENSITIVITY;
    gZ = (this->getAccelZ() - CENTER) / SENSITIVITY;
    float roll = atan2(gX, gZ) * 180.0 / PI;
    uint16_t value;
    value = map(roll, -180, 180, 0, 4095);
    smooth_roll = alpha * value + (1.0f - alpha) * smooth_roll;
    if(parameters[12].value == 3) {
        writeMCP4922(0, (uint16_t) smooth_roll);
    }
    if(parameters[13].value == 3) {
        writeMCP4922(1, (uint16_t) smooth_roll);
    }
    value = map(roll, -180, 180, 0, 127);
    if(value != roll_value && parameters[8].value != 0) {
        MIDI.sendControlChange(parameters[9].value, value, 
                parameters[8].value);
        roll_value = value;
    }
}

void MyNunchuck::handle_Pitch() {
    gX = (this->getAccelX() - CENTER) / SENSITIVITY;
    gY = (this->getAccelY() - CENTER) / SENSITIVITY;
    gZ = (this->getAccelZ() - CENTER) / SENSITIVITY;
    float pitch = atan2(gY, sqrt(gX * gX + gZ * gZ)) * 180.0 / PI;    
    uint16_t value;
    value = map(pitch, -90, 90, 0, 4095);
    smooth_pitch = alpha * value + (1.0f - alpha) * smooth_pitch;
    if(parameters[12].value == 4) {
        writeMCP4922(0, (uint16_t) smooth_pitch);
    }
    if(parameters[13].value == 4) {
        writeMCP4922(1, (uint16_t) smooth_pitch);
    }
    value = map(pitch, -90, 90, 0, 127);
    if(value != pitch_value && parameters[10].value != 0) {
        MIDI.sendControlChange(parameters[11].value, value, 
                parameters[10].value);
        pitch_value = value;
    }
}

void MyNunchuck::handle() {
    this->readData();
    this->handle_C();
    this->handle_Z();
    this->handle_JoyX(); 
    this->handle_JoyY();
    this->handle_Roll(); 
    this->handle_Pitch();
}
    
