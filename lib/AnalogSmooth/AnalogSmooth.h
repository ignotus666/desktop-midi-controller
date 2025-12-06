#ifndef ANALOGSMOOTH_H
#define ANALOGSMOOTH_H

#include <Arduino.h>

class AnalogSmooth {
public:
    AnalogSmooth(int windowSize) {}
    float analogReadSmooth(int pin) { return analogRead(pin); }
};

#endif
