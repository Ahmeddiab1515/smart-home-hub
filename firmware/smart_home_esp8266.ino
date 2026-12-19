#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

// Starter firmware: Wi-Fi + DHT22 status endpoint only.
// Do not expose this unauthenticated HTTP server to the public internet.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
#define DHT_PIN D5
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);
ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println();
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
  server.on("/status", []() {
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) {
      server.send(503, "application/json", "{\\"error\\":\\"DHT read failed\\"}");
      return;
    }
    String json = "{\\"temperature\\":" + String(t, 1) +
                  ",\\"humidity\\":" + String(h, 1) + "}";
    server.send(200, "application/json", json);
  });
  server.begin();
}
void loop() { server.handleClient(); }