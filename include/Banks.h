#ifndef BANKS_H
#define BANKS_H

#include <Arduino.h>

class Banks {
public:
    Banks(int topPin, int bottomPin, int resetPin);
    void begin();
    void update(); // Reads joystick and updates banks

    int getTopBank();
    int getBottomBank();
    int getTopNoteStart();
    int getBottomNoteStart();

    bool hasChanged(); // Returns true if bank changed, requiring display update
    void clearChanged();

    // Accessors for notes calculation
    int getTopRowOffset();
    int getBottomRowOffset();

private:
    int _topPin;
    int _bottomPin;
    int _resetPin;

    int _topBank;
    int _bottomBank;

    const int _topNoteStart = 30;
    const int _bottomNoteStart = 75;

    bool _changed;

    void setBanks();
};

#endif
