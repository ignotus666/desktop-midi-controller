#ifndef POTENTIOMETER_H
#define POTENTIOMETER_H

#include <Arduino.h>
#include <ResponsiveAnalogRead.h>
#include <Mux.h>

class Potentiometer {
public:
    Potentiometer(int index, int pinOrChannel, bool isMux, admux::Mux* muxPtr = nullptr);

    void update();
    bool hasChanged();
    int getValue();
    int getIndex();

private:
    int _index;
    int _pinOrChannel;
    bool _isMux;
    admux::Mux* _mux;

    ResponsiveAnalogRead _rar;
    int _val;
};

#endif
