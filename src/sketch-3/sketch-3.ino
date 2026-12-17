#include <WiFi.h>

String readLine(const char* prompt) {
  while (Serial.available()) Serial.read();  // clear old input
  Serial.println(prompt);
  while (!Serial.available()) delay(10);
  String s = Serial.readStringUntil('\n');
  s.replace("\r", "");
  return s;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_AP_STA);  // both at once
  WiFi.softAP("ESP32_Network", "12345678");
  Serial.print("Own Wi-Fi on. AP IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) return;

  String ssid = readLine("Enter home Wi-Fi name:");
  String pass = readLine("Enter password:");

  WiFi.disconnect();
  WiFi.begin(ssid.c_str(), pass.c_str());
  Serial.print("Connecting");
  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < 15000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("\nConnected! Home IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.print("\nunable to connect!: ");
  }
}
