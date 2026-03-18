#ifdef ARDUINO_ARCH_AVR
#include <SoftwareSerial.h>
#endif

#include <Wire.h>
#include <HUSKYLENS.h>
#include <Arduino.h>

#define PIN_RELE_PUERTA 8

HUSKYLENS huskylens;

bool modoManual = false;
unsigned long tiempoManual = 0;
const unsigned long DURACION_MANUAL = 10000;

void puerta_init()
{
  Serial.begin(9600);
  pinMode(PIN_RELE_PUERTA, OUTPUT);
  digitalWrite(PIN_RELE_PUERTA, LOW);
  Wire.begin();

  while (!huskylens.begin(Wire))
    delay(100);
}

void abrirPuerta()
{
  Serial.println("Puerta abierta");
  digitalWrite(PIN_RELE_PUERTA, HIGH);
  delay(2000);
  digitalWrite(PIN_RELE_PUERTA, LOW);
}

void puerta_update()
{
  // Leer comandos de ESP32
  if (Serial.available())
  {
    String cmd = Serial.readStringUntil('\n');
    if (cmd == "PUERTA_OPEN")
    {
      abrirPuerta();
      modoManual = true;
      tiempoManual = millis();
    }
  }

  // Modo manual temporal
  if (modoManual)
  {
    if (millis() - tiempoManual > DURACION_MANUAL)
      modoManual = false;
    else
      return;
  }

  // Reconocimiento facial
  if (huskylens.request())
  {
    if (huskylens.available())
      abrirPuerta();
  }
}

void setup() { puerta_init(); }
void loop() { puerta_update(); }