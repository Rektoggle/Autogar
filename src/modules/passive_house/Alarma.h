#ifndef ALARMA_H
#define ALARMA_H

#include <Arduino.h>

class Alarma {
public:
    Alarma();
    void activar();
    void desactivar();
    bool estaActivada();

private:
    bool _activada;
};

#endif
