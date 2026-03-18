#include <Arduino.h>
#include "VoiceControl.h"

#define VOICE_SERIAL Serial2

void voice_init()
{
    VOICE_SERIAL.begin(9600);
}

Command voice_update()
{
    if (VOICE_SERIAL.available())
    {
        int cmd = VOICE_SERIAL.read();

        switch (cmd)
        {
        case 0:
            return CMD_ALARMA_ON;

        case 1:
            return CMD_ALARMA_OFF;

        case 2:
            return CMD_PERSIANA_UP;

        case 3:
            return CMD_PERSIANA_DOWN;

        case 4:
            return CMD_PUERTA_ABRIR;

        default:
            return CMD_NONE;
        }
    }

    return CMD_NONE;
}