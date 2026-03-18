#include <Arduino.h>
#include "Command_manager.h"

/*
UART conexiones ESP32

Serial1 -> Arduino ALARMA
Serial2 -> Arduino PERSIANA
Serial  -> USB debug
*/

#define ALARMA_SERIAL Serial1
#define PERSIANA_SERIAL Serial2

void command_init()
{
    ALARMA_SERIAL.begin(9600);
    PERSIANA_SERIAL.begin(9600);
}

void command_execute(Command cmd)
{
    switch (cmd)
    {

    case CMD_ALARMA_ON:
        Serial.println("CMD: ALARMA_ON");
        ALARMA_SERIAL.println("ALARMA_ON");
        break;

    case CMD_ALARMA_OFF:
        Serial.println("CMD: ALARMA_OFF");
        ALARMA_SERIAL.println("ALARMA_OFF");
        break;

    case CMD_PERSIANA_UP:
        Serial.println("CMD: PERSIANA_UP");
        PERSIANA_SERIAL.println("PERSIANA_UP");
        break;

    case CMD_PERSIANA_DOWN:
        Serial.println("CMD: PERSIANA_DOWN");
        PERSIANA_SERIAL.println("PERSIANA_DOWN");
        break;

    case CMD_PUERTA_ABRIR:
        Serial.println("CMD: PUERTA_ABRIR");
        ALARMA_SERIAL.println("PUERTA_ABRIR");
        break;

    default:
        break;
    }
}