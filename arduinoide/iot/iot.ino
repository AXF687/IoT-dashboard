#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>


const char* ssid = "IIL";
const char* password = "yusuffattah";


void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("🚀 Mulai koneksi WiFi...");


  WiFi.begin(ssid, password);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    attempts++;
    if (attempts > 20) {
      Serial.println("\n❌ Gagal konek WiFi. Cek SSID/Password lo bro.");
      return;
    }
  }


  Serial.println("\n✅ WiFi Terkoneksi!");
  Serial.print("📶 IP Address: ");
  Serial.println(WiFi.localIP());
}


void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;


    float suhu = random(200, 401) / 10.0;        // 20.0 - 40.0
    float kelembapan = random(700, 901) / 10.0;  // 70.0 - 90.0


    // Buat JSON-nya pake ArduinoJson
    StaticJsonDocument<128> doc;
    doc["esp_suhu"] = suhu;
    doc["esp_kelembapan"] = kelembapan;


    String jsonString;
    serializeJson(doc, jsonString);


    String server = "http://192.168.x.x/iot-dashboard/";
    http.begin(server);
    http.addHeader("Content-Type", "application/json");


    Serial.print("📡 Kirim POST ke: ");
    Serial.println(server);
    Serial.print("📦 Payload JSON: ");
    Serial.println(jsonString);


    int httpCode = http.POST(jsonString);


    if (httpCode > 0) {
      Serial.print("✅ HTTP Response: ");
      Serial.println(httpCode);
      String response = http.getString();
      Serial.print("📥 Server Response: ");
      Serial.println(response);
    } else {
      Serial.print("❌ Gagal kirim. Error: ");
      Serial.println(http.errorToString(httpCode));
    }


    http.end();
  } else {
    Serial.println("⚠️ WiFi putus, nyoba reconnect...");
    WiFi.reconnect();
  }


  delay(1000);
}
