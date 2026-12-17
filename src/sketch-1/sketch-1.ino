#include <WiFi.h>

const char* ssid = "ESP32_Network";
const char* pass = "12345678";   // min 8 characters

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(ssid, pass)) {
    Serial.print("AP started. IP: ");
    Serial.println(WiFi.softAPIP());
  } else Serial.println("AP failed");
}

void loop() {
  Serial.printf("Devices connected: %d\n", WiFi.softAPgetStationNum());
  delay(3000);
}
