#ifndef RESPONSIVEANALOGREAD_H
#define RESPONSIVEANALOGREAD_H

#include <Arduino.h>

class ResponsiveAnalogRead {
public:
    ResponsiveAnalogRead(int pin, bool sleepEnable, float snapMultiplier) {}
    void update(int val) { _val = val; }
    void setActivityThreshold(float val) {}
    bool hasChanged() { return true; } // Always return true for mock to simulate activity if needed, or false.
    int getValue() { return _val; } // Helper if needed
private:
    int _val = 0;
};

#endif
