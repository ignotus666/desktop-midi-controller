#include "Potentiometer.h"

Potentiometer::Potentiometer(int index, int pinOrChannel, bool isMux, admux::Mux* muxPtr)
    : _index(index), _pinOrChannel(pinOrChannel), _isMux(isMux), _mux(muxPtr),
      _rar(0, true, 0.04), _val(0)
{
}

void Potentiometer::update() {
    int rawVal = 0;
    if (_isMux && _mux != nullptr) {
        rawVal = _mux->read(_pinOrChannel);
    } else {
        rawVal = analogRead(_pinOrChannel);
    }

    _rar.update(rawVal);
    _rar.setActivityThreshold(13.0);
    _val = rawVal; // The original code uses updated value from read, but also updates RAR
    // "int pot1Val = mux.read(7); pot1.update(pot1Val);"
    // Then later "int updatedVal[12] = {pot1Val, ...}"
    // But then "potVal = updatedVal[p];" inside logic.
    // The hasChanged() comes from rar.
}

bool Potentiometer::hasChanged() {
    return _rar.hasChanged();
}

int Potentiometer::getValue() {
    return _val;
}

int Potentiometer::getIndex() {
    return _index;
}
