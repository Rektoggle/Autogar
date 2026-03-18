#include <Arduino.h>

// UART hacia Arduinos
#define RXD1 16
#define TXD1 17

// --------------------------------
// Inicialización
// --------------------------------
void setup()
{
  Serial.begin(115200);                        // Monitor PC
  Serial1.begin(9600, SERIAL_8N1, RXD1, TXD1); // Comunicación con Arduino

  Serial.println("Sistema de control por voz iniciado");
}

// --------------------------------
// Enviar comando a Arduino
// --------------------------------
void enviarComando(String cmd)
{
  Serial1.println(cmd); // Enviar comando
  Serial.print("Enviado: ");
  Serial.println(cmd);
}

// --------------------------------
// Loop principal
// --------------------------------
void loop()
{
  // ----------------------------
  // SIMULACIÓN DE VOZ (por ahora)
  // escribes en monitor serie
  // ----------------------------
  if (Serial.available())
  {
    String comando = Serial.readStringUntil('\n');
    comando.trim();

    // ------------------------
    // PUERTA
    // ------------------------
    if (comando == "puerta")
    {
      enviarComando("PUERTA_OPEN");
    }

    // ------------------------
    // PERSIANA
    // ------------------------
    else if (comando == "subir persiana")
    {
      enviarComando("PERSIANA_UP");
    }
    else if (comando == "bajar persiana")
    {
      enviarComando("PERSIANA_DOWN");
    }

    // ------------------------
    // ALARMA
    // ------------------------
    else if (comando == "activar alarma")
    {
      enviarComando("ALARMA_ON");
    }
    else if (comando == "desactivar alarma")
    {
      enviarComando("ALARMA_OFF");
    }

    else
    {
      Serial.println("Comando no reconocido");
    }
  }
}