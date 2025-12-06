#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include "Banks.h"

class Display {
public:
    Display();
    void begin();
    void showBootMessage();
    void drawInterface();
    void clear();

    // Updates specific areas
    void updatePotValue(int value, int note, int potIndex, bool isMic, bool isVol);
    void clearPotValue();

    void printBankInfo(Banks& banks);

    void showUsbStatus();
    void showBatteryStatus(int percent, float voltage);

private:
    Adafruit_SSD1306 _display;

    void drawLines();
};

#endif
