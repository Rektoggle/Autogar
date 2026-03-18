#ifndef VOICECONTROL_H
#define VOICECONTROL_H

#include <Arduino.h>

class VoiceControl
{
public:
    void begin();     // inicializa el módulo de voz
    int getCommand(); // devuelve ID del comando reconocido
};

#endif