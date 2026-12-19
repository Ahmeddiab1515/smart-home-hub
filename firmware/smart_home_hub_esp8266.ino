#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>
// Smart Home Hub starter for NodeMCU ESP8266.
// DHT22 status endpoint only. Relay control and secure remote access are NOT enabled.
const char* WIFI_NAME = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
#define DHT_PIN D5
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);
ESP8266WebServer server(80);
void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println(); Serial.print("ESP8266 IP: "); Serial.println(WiFi.localIP());
  server.on("/api/status", []() {
    float t=dht.readTemperature(), h=dht.readHumidity();
    String json = "{\"temperature\":" + String(isnan(t)?-999:t,1) +
                  ",\"humidity\":" + String(isnan(h)?-999:h,1) + "}";
    server.sendHeader("Access-Control-Allow-Origin","*");
    server.send(200,"application/json",json);
  });
  server.begin();
}
void loop(){ server.handleClient(); }