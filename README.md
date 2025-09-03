# 🍇 IoT para Vinherias com ESP32 e FIWARE  

Projeto desenvolvido para o Checkpoint 4 da disciplina EDGE COMPUTING & COMPUTER SYSTEMS (FIAP).  

A ideia é mostrar na prática como usar IoT com ESP32 para monitorar uma vinheria. O microcontrolador coleta dados de sensores de temperatura, umidade e luminosidade e envia tudo para a nuvem usando o FIWARE Descomplicado - Orion Context Broker.  

## 👩‍💻 Integrantes
- Prof. Paulo Marcotti (PF2150)  
- Julia Cabral Cruz (RM565583)  
- Julia Silva Santos (RM564670)  
- Luana Luo (RM562271)  
- Sidyellen de Souza Sena (RM566408)  


## 🔎 O que o projeto faz
- Conecta o **ESP32** ao Wi-Fi  
- Lê dados de dois sensores:  
  - 🌡️ **DHT22** → temperatura e umidade  
  - 💡 **LDR** → luminosidade  
- Monta os dados no formato **NGSI v2**  
- Envia periodicamente para o **Orion Context Broker**  
- Permite consultar os dados pela API do FIWARE, e a gente validou tudo usando o **Postman**  

## 🛜 Link do Projeto no Wokwi
[Checkpoint 4 - Vinheria IoT](https://wokwi.com/projects/440834726726373377)

## 💻 Código .INO
   ```cpp
    #include <WiFi.h>
    #include <HTTPClient.h>
    #include <DHT.h>

    // ---------------- CONFIGURAÇÃO ----------------

    // WiFi
    const char* WIFI_SSID = "Nome da rede";
    const char* WIFI_PASS = "Senha da rede";

    // FIWARE
    const char* FIWARE_IP   = "http://IP:1026";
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

   ```


## ⚙️ Como configurar o projeto

1. **Clone o repositório**  
   ```bash
   git clone https://github.com/julia-ccruz/vinheria-iot.git
   ```

2. **Abra o código no Arduino IDE** e instale as bibliotecas:  
   - `DHT sensor library`  
   - `Adafruit Unified Sensor`  

3. **Configure o Wi-Fi** no código:  
   ```cpp
   const char* WIFI_SSID = "Insira o nome da sua rede";
   const char* WIFI_PASS = "Insira a senha da sua rede";
   ```

4. **Ajuste o endpoint do FIWARE**:  
   ```cpp
   const char* FIWARE_IP   = "http://SEU-IP:1026";
   const char* ENTITY_ID   = "VineyardDevice001";
   const char* SERVICE     = "vineyard";
   const char* SERVICEPATH = "/";
   ```

5. **Faça o upload para o ESP32** e abra o monitor serial.  



## 📡 Estrutura dos dados enviados

Payload que o ESP32 manda para o FIWARE:  
```json
{
  "temperature": { "value": 23.45 },
  "humidity": { "value": 60.12 },
  "luminosity": { "value": 300.00 }
}
```



## 🧪 Como verificar os dados no Postman

Depois que o ESP32 começar a enviar as informações, dá para consultar no **Postman**:  

- **GET** entidade no Orion:  
  ```
  GET http://SEU-IP:1026/v2/entities/VineyardDevice001
  Headers:
  Fiware-Service: vineyard
  Fiware-ServicePath: /
  ```

Assim conseguimos ver em tempo real se os dados de temperatura, umidade e luminosidade estão chegando corretamente.  



## 📖 Referências
[FIWARE Descomplicado](https://github.com/fabiocabrini/fiware/blob/main/FIWARE%20Descomplicado.postman_collection.json)  
[ESP32 Mahindra](https://github.com/ryanbritodev/esp32-mahindra/blob/main/README.md?plain=1)  
 

