#include "Battery.h"

Battery::Battery(int pin)
    : _pin(pin), _smoother(400), _currentLevel(0), _lastReading(-20000), _usbOn(false) {
}

void Battery::begin() {
    // Check for USB power (logic from original code)
    // "If it reads under 613 (3.0v) it's on USB power."
    // Note: The original code used analogRead(A4) in setup, while passing battPin=4 to smoother.
    // We assume _pin is the correct pin (A4).
    if (analogRead(_pin) <= 613) {
        _usbOn = true;
    }
}

void Battery::update() {
    _currentLevel = _smoother.analogReadSmooth(_pin);
}

bool Battery::shouldUpdateDisplay() {
    if (_usbOn) return false;

    if (millis() - _lastReading >= 20000) {
        return true;
    }
    return false;
}

void Battery::resetDisplayTimer() {
    _lastReading = millis();
}

int Battery::getPercentage() {
    int voltagePerc = (int)_currentLevel;
    voltagePerc = map(voltagePerc, 602, 813, 0, 100);
    voltagePerc = constrain(voltagePerc, 0, 100);
    return voltagePerc;
}

float Battery::getVoltage() {
    return _currentLevel * (5.09 / 1023.0);
}

bool Battery::isUsbPowered() {
    return _usbOn;
}
