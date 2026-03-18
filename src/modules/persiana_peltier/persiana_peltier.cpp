#include <DHT.h>
#define DHTPIN 2
#define DHTTYPE DHT11
#define RELE_PIN 7
#define LDR_PIN A0
#define SUBIR_PERSIANA 9
#define BAJAR_PERSIANA 10

const float UMBRAL_TEMPERATURA = 21.0; // grados Celsius
const int UMBRAL_LUZ = 200;            // valor analógico (0-1023)

DHT dht(DHTPIN, DHTTYPE);

enum EstadoPersiana
{
  SUBIDA,
  BAJADA
};

EstadoPersiana estadoPersiana = BAJADA;

bool modoManual = false;
unsigned long tiempoManual = 0;
const unsigned long DURACION_MANUAL = 20000; // 20 segundos

void persiana_init()
{
  Serial.begin(9600);
  dht.begin();

  pinMode(RELE_PIN, OUTPUT);
  pinMode(SUBIR_PERSIANA, OUTPUT);
  pinMode(BAJAR_PERSIANA, OUTPUT);

  // Asegurarse de que todo empieza apagado
  digitalWrite(RELE_PIN, LOW);
  digitalWrite(SUBIR_PERSIANA, LOW);
  digitalWrite(BAJAR_PERSIANA, LOW);
}

void subirPersiana()
{
  Serial.println("Subiendo persiana (comando voz)");

  digitalWrite(SUBIR_PERSIANA, HIGH);
  delay(1200);
  digitalWrite(SUBIR_PERSIANA, LOW);

  estadoPersiana = SUBIDA;
}

void bajarPersiana()
{
  Serial.println("Bajando persiana (comando voz)");

  digitalWrite(BAJAR_PERSIANA, HIGH);
  delay(800);
  digitalWrite(BAJAR_PERSIANA, LOW);

  estadoPersiana = BAJADA;
}

void persiana_update()
{

  if (Serial.available())
  {
    String cmd = Serial.readStringUntil('\n');

    if (cmd == "PERSIANA_UP")
    {
      subirPersiana();
      modoManual = true;
      tiempoManual = millis();
    }

    if (cmd == "PERSIANA_DOWN")
    {
      bajarPersiana();
      modoManual = true;
      tiempoManual = millis();
    }
  }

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

  // Leer temperatura
  float temperatura = dht.readTemperature();

  // Leer luz
  int luz = analogRead(LDR_PIN);

  // Mostrar valores
  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.print(" C, Luz: ");
  Serial.println(luz);

  // Control del relé (calentar o no)
  if (!isnan(temperatura))
  {
    if (temperatura < UMBRAL_TEMPERATURA)
    {
      digitalWrite(RELE_PIN, HIGH); // activar calefacción
    }
    else
    {
      digitalWrite(RELE_PIN, LOW); // desactivar
    }
  }

  // Control de persiana
  if (luz >= UMBRAL_LUZ && estadoPersiana != SUBIDA)
  {
    // Subir persiana
    Serial.println("Subiendo persiana...");
    digitalWrite(SUBIR_PERSIANA, HIGH);
    delay(1200); // esperar mientras sube
    digitalWrite(SUBIR_PERSIANA, LOW);
    estadoPersiana = SUBIDA;
  }
  else if (luz < UMBRAL_LUZ && estadoPersiana != BAJADA)
  {
    // Bajar persiana
    Serial.println("Bajando persiana...");
    digitalWrite(BAJAR_PERSIANA, HIGH);
    delay(800); // esperar mientras baja
    digitalWrite(BAJAR_PERSIANA, LOW);
    estadoPersiana = BAJADA;
  }

  delay(2000); // Esperar antes de siguiente lectura
}
