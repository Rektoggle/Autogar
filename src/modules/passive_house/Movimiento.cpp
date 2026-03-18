#include "Movimiento.h"

Movimiento::Movimiento(int pinPIR, int pinBuzzer) : _pinPIR(pinPIR), _pinBuzzer(pinBuzzer), _ultimoSonido(0) {
    pinMode(_pinPIR, INPUT);
    pinMode(_pinBuzzer, OUTPUT);
}

bool Movimiento::detectar() {
    return digitalRead(_pinPIR) == HIGH;  // Movimiento detectado cuando el PIR está en HIGH
}

void Movimiento::sonar() {
    unsigned long ahora = millis();
    if (ahora - _ultimoSonido > 500) {  // Sonido intermitente cada 500ms
        digitalWrite(_pinBuzzer, !digitalRead(_pinBuzzer));  // Cambiar el estado del buzzer
        _ultimoSonido = ahora;
    }
}
