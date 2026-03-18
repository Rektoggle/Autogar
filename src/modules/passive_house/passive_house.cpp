#include <Arduino.h>
#include "Alarma.h"
#include "Boton.h"
#include "Movimiento.h"
#include "CorreoSMTP.h"
#include <WiFi.h>

// Pines
#define PIN_BOTON 5
#define PIN_PIR 12
#define PIN_BUZZER 13

Alarma alarma;
Boton boton(PIN_BOTON);
Movimiento movimiento(PIN_PIR, PIN_BUZZER);
CorreoSMTP correoSMTP;

void alarma_init()
{
    Serial.begin(9600);

    WiFi.begin("tu-SSID", "tu-contraseña"); // Cambiar
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(1000);
        Serial.println("Conectando a WiFi...");
    }
    Serial.println("WiFi conectada");
}

void alarma_update()
{
    // Leer comandos de ESP32
    if (Serial.available())
    {
        String cmd = Serial.readStringUntil('\n');
        if (cmd == "ALARMA_ON")
            alarma.activar();
        if (cmd == "ALARMA_OFF")
            alarma.desactivar();
    }

    // Lógica automática
    if (boton.pulsado())
        alarma.activar();
    if (movimiento.detectar())
    {
        correoSMTP.enviarCorreo("Alarma activada: Movimiento detectado");
        movimiento.sonar();
    }

    delay(100);
}

void setup() { alarma_init(); }
void loop() { alarma_update(); }