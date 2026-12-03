/**
 * @file Bass.cpp
 */

#include <MIDI.h>
#include "../Time.h"
#include "../Modules.h"
#include "../midi.h"
#include "../dac.h"
#include "../encoder.h"
#include "Bass.h"

using namespace MIDI_NAMESPACE;
extern MidiInterface<SerialMIDI<HardwareSerial>> MIDI; /**<interface MIDI*/

void Bass::startPlay(byte pitch) {
    this->parameters[2 + noteIndex].buffer = pitch;
    startPlayMIDI(pitch);
    startPlayCV(pitch);
    startPlayGate();
}

void Bass::stopPlay(byte pitch) {
    stopPlayMIDI(pitch);
    stopPlayGate();
    noteIndex = (noteIndex + 1) % this->parameters[0].value; 
}

void Bass::execute() {
    if(this->parameters[0].value == 0) {
        return ;
    }
    if(Time::newTick) {
        if(Time::tick % 6 == 0) {
            if(count == 0) {
                startPlay(this->parameters[2 + noteIndex].value);
                start = Time::tick;
            }
            count = (count + 1) % this->parameters[7].value;
        } else if (Time::tick == start + this->parameters[1].value) {
            stopPlay(this->parameters[2 + noteIndex].buffer);
        }
    }
}

void Bass::l_handlePress() {
    Modules::current = PLAY; 
    Display::newPage();
}

void Bass::r_handlePress() {
}

void Bass::handleNoteOn(byte channel, byte pitch, byte velocity) {
    if(channel != this->io[0].value) {
        return;
    }
    if(this->parameters[0].value == 0) {
        return ;
    }
    startPlay(this->parameters[2 + noteIndex].value);
}

void Bass::handleNoteOff(byte channel, byte pitch, byte velocity) {
    if(channel != this->io[0].value) {
        return;
    }
    if(this->parameters[0].value == 0) {
        return ;
    }
    stopPlay(this->parameters[2 + noteIndex].buffer);
}
