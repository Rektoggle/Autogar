#ifndef MOVIMIENTO_H
#define MOVIMIENTO_H

#include <Arduino.h>

class Movimiento {
public:
    Movimiento(int pinPIR, int pinBuzzer);
    bool detectar();
    void sonar();

private:
    int _pinPIR;
    int _pinBuzzer;
    unsigned long _ultimoSonido;
};

#endif
