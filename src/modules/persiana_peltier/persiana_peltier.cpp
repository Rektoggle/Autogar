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

void persiana_init()
{
  Serial.begin(9600);
  dht.begin();

  pinMode(RELE_PIN, OUTPUT);
  pinMode(SUBIR_PERSIANA, OUTPUT);
  pinMode(BAJAR_PERSIANA, OUTPUT);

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
  // Leer comandos de ESP32
  if (Serial.available())
  {
    String cmd = Serial.readStringUntil('\n');
    if (cmd == "PERSIANA_UP")
      subirPersiana();
    if (cmd == "PERSIANA_DOWN")
      bajarPersiana();
  }

  // Lógica automática de luz y temperatura
  float temperatura = dht.readTemperature();
  int luz = analogRead(LDR_PIN);

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.print(" C, Luz: ");
  Serial.println(luz);

  if (!isnan(temperatura))
  {
    digitalWrite(RELE_PIN, temperatura < UMBRAL_TEMPERATURA ? HIGH : LOW);
  }

  if (luz >= UMBRAL_LUZ && estadoPersiana != SUBIDA)
    subirPersiana();
  else if (luz < UMBRAL_LUZ && estadoPersiana != BAJADA)
    bajarPersiana();

  delay(2000);
}

void setup() { persiana_init(); }
void loop() { persiana_update(); }