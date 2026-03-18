#include <Arduino.h>
#include "modules/voice_control/VoiceControl.h"

// Pines serial para cada Arduino
#define SERIAL_PERSIANA_TX 16
#define SERIAL_PUERTA_TX 17
#define SERIAL_ALARMA_TX 18

HardwareSerial PersianaSerial(1);
HardwareSerial PuertaSerial(2);
HardwareSerial AlarmaSerial(2); // Puedes usar la misma Serial del ejemplo o cambiar a otro puerto

VoiceControl voice;

void setup()
{
  Serial.begin(115200);
  Serial.println("Cerebro central iniciado");

  // Inicializar puerto de voz
  voice.begin();

  // Inicializar Serial para cada Arduino
  PersianaSerial.begin(9600, SERIAL_8N1, -1, SERIAL_PERSIANA_TX);
  PuertaSerial.begin(9600, SERIAL_8N1, -1, SERIAL_PUERTA_TX);
  AlarmaSerial.begin(9600, SERIAL_8N1, -1, SERIAL_ALARMA_TX);
}

void loop()
{
  // Leer comando de voz
  int cmd = voice.getCommand();
  if (cmd == -1)
    return;

  switch (cmd)
  {
  case 0: // Encender alarma
    Serial.println("Comando: ENCENDER ALARMA");
    AlarmaSerial.println("ALARMA_ON");
    break;

  case 1: // Apagar alarma
    Serial.println("Comando: APAGAR ALARMA");
    AlarmaSerial.println("ALARMA_OFF");
    break;

  case 2: // Abrir puerta
    Serial.println("Comando: ABRIR PUERTA");
    PuertaSerial.println("PUERTA_OPEN");
    break;

  case 3: // Subir persiana
    Serial.println("Comando: SUBIR PERSIANA");
    PersianaSerial.println("PERSIANA_UP");
    break;

  case 4: // Bajar persiana
    Serial.println("Comando: BAJAR PERSIANA");
    PersianaSerial.println("PERSIANA_DOWN");
    break;

  default:
    Serial.println("Comando desconocido");
  }

  delay(200); // Pequeña pausa para estabilidad
}