#include "VoiceControl.h"
#include <Arduino.h>

// Cambia Serial1 por el puerto que tengas conectado a tu módulo de voz
#define VOICE_SERIAL Serial1

void VoiceControl::begin()
{
    VOICE_SERIAL.begin(9600); // Velocidad del módulo de voz
    Serial.println("VoiceControl inicializado");
}

int VoiceControl::getCommand()
{
    if (VOICE_SERIAL.available())
    {
        int cmd = VOICE_SERIAL.read(); // Recibe ID del comando
        Serial.print("Comando recibido: ");
        Serial.println(cmd);
        return cmd;
    }
    return -1; // Ningún comando recibido
}