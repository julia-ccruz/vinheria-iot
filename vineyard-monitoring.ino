/* 
------------------ FIAP --------------------
CHECKPOINT 4 - Edge - Hands-On de Vinherias com Cloud IoT
EDGE COMPUTING & COMPUTER SYSTEMS
Participantes:
Prof. Paulo Marcotti PF2150
Julia Cabral Cruz RM565583
Julia Silva Santos RM564670
Luana Luo RM562271
Sidyellen de Souza Sena RM566408
--------------------------------------------

Este projeto foi desenvolvido como parte da entrega
para o Checkpoint 4 da matéria EDGE COMPUTING & COMPUTER SYSTEMS.

A atividade demonstra uma aplicação de Internet das Coisas (IoT) 
usando o microcontrolador ESP32 para monitorar
dados ambientais de uma vinheria.

Sensores utilizados:
- DHT22: mede a temperatura e a umidade
- LDR: mede a luminosidade

Os dados são enviados para a nuvem via Wi-Fi e armazenados
no Fiware.
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// ---------------- CONFIGURAÇÃO ----------------

// WiFi
const char* WIFI_SSID = "{Nome da Rede}";  
const char* WIFI_PASS = "{Senha da Rede}";

// FIWARE
const char* FIWARE_IP   = "http://{IP}:1026";
const char* ENTITY_ID   = "VineyardDevice001";
const char* SERVICE     = "vineyard";
const char* SERVICEPATH = "/";

// Sensores
#define DHTPIN 15 // Pino conectado ao DHT22
#define DHTTYPE DHT22 // Tipo de sensor
DHT dht(DHTPIN, DHTTYPE);

#define LDR_PIN 34   // Pino conectado ao LDR

// --------------------------------------------------------

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Conexão WiFi
  Serial.println("Conectando ao WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado!");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    // Leitura dos sensores
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    int ldrValue = analogRead(LDR_PIN);
    float luminosity = map(ldrValue, 0, 4095, 0, 1000); // Lux aproximado

    // Verifica falha no DHT22
    if (isnan(h) || isnan(t)) {
      Serial.println("Erro ao ler o DHT22!");
      return;
    }

    // Montando o JSON no formato NGSI v2
    String jsonPayload = "{";
    jsonPayload += "\"temperature\": {\"value\": " + String(t, 2) + "},";
    jsonPayload += "\"humidity\": {\"value\": " + String(h, 2) + "},";
    jsonPayload += "\"luminosity\": {\"value\": " + String(luminosity, 2) + "}";
    jsonPayload += "}";

    // Montando a URL para atualizar a entidade
    String url = String(FIWARE_IP) + "/v2/entities/" + ENTITY_ID + "/attrs";

    // Enviando os dados para o Orion
    HTTPClient http;
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Fiware-Service", SERVICE);
    http.addHeader("Fiware-ServicePath", SERVICEPATH);

    int httpCode = http.POST(jsonPayload);

    // Tratando a resposta
    if (httpCode > 0) {
      Serial.print("Dados enviados! Código HTTP: ");
      Serial.println(httpCode);
      Serial.println("Payload: " + jsonPayload);
    } else {
      Serial.print("Erro HTTP: ");
      Serial.println(httpCode);
    }

    http.end();
  } else {
    Serial.println("WiFi desconectado, tentando reconectar...");
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }

  delay(5000); // Espera 5s antes de enviar de novo
}
