#ifndef BATTERY_H
#define BATTERY_H

#include <Arduino.h>
#include <AnalogSmooth.h>

class Battery {
public:
    Battery(int pin);
    void begin();
    void update();
    bool shouldUpdateDisplay();
    void resetDisplayTimer();

    int getPercentage();
    float getVoltage();
    bool isUsbPowered();

private:
    int _pin;
    AnalogSmooth _smoother;
    float _currentLevel;
    unsigned long _lastReading;
    bool _usbOn;
};

#endif
