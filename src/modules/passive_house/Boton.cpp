#include "Boton.h"

Boton::Boton(int pin) : _pin(pin) {
    pinMode(_pin, INPUT_PULLUP);
}

bool Boton::pulsado() {
    return digitalRead(_pin) == LOW;  // Botón presionado cuando está en LOW
}
