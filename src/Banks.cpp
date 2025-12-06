#include "Banks.h"

Banks::Banks(int topPin, int bottomPin, int resetPin)
    : _topPin(topPin), _bottomPin(bottomPin), _resetPin(resetPin),
      _topBank(0), _bottomBank(0), _changed(false) {
}

void Banks::begin() {
    pinMode(_topPin, INPUT);
    pinMode(_bottomPin, INPUT);
    pinMode(_resetPin, INPUT);
}

void Banks::update() {
    int topVal = analogRead(_topPin);
    int bottomVal = analogRead(_bottomPin);
    int resetVal = digitalRead(_resetPin);

    bool localChange = false;

    // Logic from bankShift()
    if (topVal == 1023 && bottomVal < 550 && bottomVal > 450) { // Joystick up
        _topBank++;
        localChange = true;
    }

    if (topVal == 0 && bottomVal < 550 && bottomVal > 450) { // Joystick down
        _topBank--;
        localChange = true;
    }

    if (bottomVal == 0 && topVal < 550 && topVal > 450) { // Joystick right
        _bottomBank++;
        localChange = true;
    }

    if (bottomVal == 1023 && topVal < 550 && topVal > 450) { // Joystick left
        _bottomBank--;
        localChange = true;
    }

    if (resetVal == HIGH) {
        _topBank = 0;
        _bottomBank = 0;
        localChange = true;
    }

    if (localChange) {
        setBanks();
        _changed = true;
    }
}

void Banks::setBanks() {
    if (_topBank > 8) _topBank = 0;
    if (_topBank < 0) _topBank = 8;

    if (_bottomBank > 8) _bottomBank = 0;
    if (_bottomBank < 0) _bottomBank = 8;
}

int Banks::getTopBank() { return _topBank; }
int Banks::getBottomBank() { return _bottomBank; }
int Banks::getTopNoteStart() { return _topNoteStart; }
int Banks::getBottomNoteStart() { return _bottomNoteStart; }

bool Banks::hasChanged() { return _changed; }
void Banks::clearChanged() { _changed = false; }

int Banks::getTopRowOffset() { return _topNoteStart + (_topBank * 5); }
int Banks::getBottomRowOffset() { return _bottomNoteStart + (_bottomBank * 5); }
