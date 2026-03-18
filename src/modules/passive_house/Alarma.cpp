#include "Alarma.h"

Alarma::Alarma() : _activada(false) {}

void Alarma::activar() {
    _activada = true;
}

void Alarma::desactivar() {
    _activada = false;
}

bool Alarma::estaActivada() {
    return _activada;
}
