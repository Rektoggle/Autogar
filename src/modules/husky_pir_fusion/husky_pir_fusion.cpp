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

// --------------------------------
// Inicialización
// --------------------------------
void puerta_init()
{
  Serial.begin(9600);

  pinMode(PIN_RELE_PUERTA, OUTPUT);
  digitalWrite(PIN_RELE_PUERTA, LOW);

  Wire.begin();

  while (!huskylens.begin(Wire))
  {
    Serial.println("HuskyLens no conectado");
    delay(100);
  }

  Serial.println("HuskyLens listo");
}

// --------------------------------
// Abrir puerta
// --------------------------------
void abrirPuerta()
{
  Serial.println("Puerta abierta");

  digitalWrite(PIN_RELE_PUERTA, HIGH);
  delay(2000);
  digitalWrite(PIN_RELE_PUERTA, LOW);
}

// --------------------------------
// Loop del sistema
// --------------------------------
void puerta_update()
{

  // ---------------------------
  // COMANDO DESDE ESP32 (VOZ)
  // ---------------------------
  if (Serial.available())
  {
    String cmd = Serial.readStringUntil('\n');

    if (cmd == "PUERTA_OPEN")
    {
      Serial.println("Comando por voz recibido");

      abrirPuerta();

      modoManual = true;
      tiempoManual = millis();
    }
  }

  // ---------------------------
  // MODO MANUAL TEMPORAL
  // evita que la cámara dispare
  // inmediatamente después
  // ---------------------------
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

  // ---------------------------
  // RECONOCIMIENTO FACIAL
  // ---------------------------
  if (huskylens.request())
  {
    if (huskylens.available())
    {
      Serial.println("Cara reconocida");
      abrirPuerta();
    }
  }
}

// --------------------------------
// estructura Arduino
// --------------------------------
void setup()
{
  puerta_init();
}

void loop()
{
  puerta_update();
}