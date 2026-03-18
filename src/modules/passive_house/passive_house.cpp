#include <Arduino.h>
#include "Alarma.h"
#include "Boton.h"
#include "Movimiento.h"
#include "CorreoSMTP.h"

// Pines
#define PIN_BOTON 5
#define PIN_PIR 12
#define PIN_BUZZER 13

// Objetos
Alarma alarma;
Boton boton(PIN_BOTON);
Movimiento movimiento(PIN_PIR, PIN_BUZZER);
CorreoSMTP correoSMTP;

// control manual por voz
bool modoManual = false;
unsigned long tiempoManual = 0;
const unsigned long DURACION_MANUAL = 20000;

// inicialización
void alarma_init()
{
    Serial.begin(9600);
}

// lógica principal
void alarma_update()
{

    // comandos desde ESP32
    if (Serial.available())
    {
        String cmd = Serial.readStringUntil('\n');
        if (cmd == "ALARMA_ON")
        {
            alarma.activar();
            modoManual = true;
            tiempoManual = millis();
        }

        if (cmd == "ALARMA_OFF")
        {
            alarma.desactivar();
            modoManual = true;
            tiempoManual = millis();
        }
    }

    // modo manual temporal
    if (modoManual)
    {
        if (millis() - tiempoManual > DURACION_MANUAL)
        {
            modoManual = false;
        }
        else
        {
            return;
        }
    }

    // funcionamiento normal

    if (boton.pulsado())
    {
        alarma.activar();
    }

    if (movimiento.detectar())
    {
        correoSMTP.enviarCorreo("Movimiento detectado");
        movimiento.sonar();
    }
}

// estructura Arduino
void setup()
{
    alarma_init();
}

void loop()
{
    alarma_update();
}
