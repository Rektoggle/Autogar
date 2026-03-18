#ifndef BOTON_H
#define BOTON_H

#include <Arduino.h>

class Boton {
public:
    Boton(int pin);
    bool pulsado();

private:
    int _pin;
};

#endif
