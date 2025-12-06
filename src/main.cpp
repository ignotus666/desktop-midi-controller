#include <Arduino.h>
#include <MIDI.h>
#include <Mux.h>
#include "Display.h"
#include "Banks.h"
#include "Battery.h"
#include "Potentiometer.h"

using namespace admux;

// --- Global Objects ---
MIDI_CREATE_DEFAULT_INSTANCE();

// Mux setup
Mux mux(admux::Pin(A0, INPUT, PinType::Analog), Pinset(7, 6, 5));

// Components
// Pins from original: topRowShift=A5, bottomRowShift=A6, shiftReset=10
Banks banks(A5, A6, 10);
// Battery Pin: 4
Battery battery(4);
Display display;

// Potentiometers
// Indices 0-11
// 0: mux 7
// 1: mux 5
// 2: mux 3
// 3: mux 1
// 4: A3
// 5: A1
// 6: mux 6
// 7: mux 4
// 8: mux 2
// 9: mux 0
// 10: A2
// 11: A7
Potentiometer* pots[12];

// State
long unsigned startCount = 0;
int activePotTime = 400;
byte activePot = 0;
byte oldActivePot = 0;

const byte activityLed = 1;
const byte midiLed = 2;
bool fHasLooped = false;

// Helper for LED flash
void ledFlash() {
    digitalWrite(activityLed, HIGH);
    digitalWrite(midiLed, HIGH);
    delay(20);
    digitalWrite(activityLed, LOW);
    digitalWrite(midiLed, LOW);
    delay(70);
    digitalWrite(activityLed, HIGH);
    digitalWrite(midiLed, HIGH);
    delay(20);
    digitalWrite(activityLed, LOW);
    digitalWrite(midiLed, LOW);
    delay(330);
}

void setup() {
    pinMode(activityLed, OUTPUT);
    pinMode(midiLed, OUTPUT);

    // Initialize components
    display.begin();
    delay(2000);
    display.showBootMessage();
    delay(3000);

    // Boot LED sequence
    if (!fHasLooped) {
        for (int x = 0; x < 2; x++) {
            ledFlash();
        }
        fHasLooped = true;
    }

    display.drawInterface();

    banks.begin();
    display.printBankInfo(banks);

    battery.begin();
    if (battery.isUsbPowered()) {
        display.showUsbStatus();
    }

    // Initialize Potentiometers
    pots[0] = new Potentiometer(0, 7, true, &mux);
    pots[1] = new Potentiometer(1, 5, true, &mux);
    pots[2] = new Potentiometer(2, 3, true, &mux);
    pots[3] = new Potentiometer(3, 1, true, &mux);
    pots[4] = new Potentiometer(4, A3, false);
    pots[5] = new Potentiometer(5, A1, false);
    pots[6] = new Potentiometer(6, 6, true, &mux);
    pots[7] = new Potentiometer(7, 4, true, &mux);
    pots[8] = new Potentiometer(8, 2, true, &mux);
    pots[9] = new Potentiometer(9, 0, true, &mux);
    pots[10] = new Potentiometer(10, A2, false);
    pots[11] = new Potentiometer(11, A7, false);

    MIDI.begin();
}

void loop() {
    // Clear Pot info after timeout
    if (millis() - startCount > 4000) {
        display.clearPotValue();
    }

    // Turn off MIDI LED
    if (millis() - startCount > 5) {
        digitalWrite(midiLed, LOW);
    }

    // Battery Check
    battery.update();
    if (battery.shouldUpdateDisplay()) {
        display.showBatteryStatus(battery.getPercentage(), battery.getVoltage());
        battery.resetDisplayTimer();
    }

    // Banks Logic
    banks.update();
    if (banks.hasChanged()) {
        display.printBankInfo(banks);
        ledFlash();
        banks.clearChanged();
    }

    // Pots Logic
    for (int p = 0; p < 12; p++) {
        pots[p]->update();
    }

    for (int p = 0; p < 12; p++) {
        if (pots[p]->hasChanged()) {
            int newActivePot = p;

            if (millis() > 7000) { // Boot delay
                int potVal = pots[p]->getValue();
                byte ccNote = 0;

                // Calculate ccNote logic
                if (p < 5) {
                    ccNote = banks.getTopRowOffset() + p;
                }
                if (p > 5 && p < 11) {
                    ccNote = banks.getBottomRowOffset() + (p - 6);
                }
                if (p == 11) ccNote = 127; // Master Vol
                if (p == 5) ccNote = 126;  // Mic Vol

                // Active pot locking logic
                bool samePot = (newActivePot == oldActivePot && oldActivePot == activePot);
                bool timeExpired = (millis() - startCount > (unsigned long)activePotTime);

                if (samePot || timeExpired) {
                    MIDI.sendControlChange(ccNote, potVal / 8, 1);
                    activePot = newActivePot;
                    startCount = millis();
                    digitalWrite(midiLed, HIGH);

                    bool isMic = (p == 5);
                    bool isVol = (p == 11);
                    display.updatePotValue(potVal / 8, ccNote, p, isMic, isVol);
                }
            }
        }
    }

    if (millis() - startCount < (unsigned long)activePotTime) {
        oldActivePot = activePot;
    }
}
