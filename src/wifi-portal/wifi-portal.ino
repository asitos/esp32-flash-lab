#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "ESP32-Setup";
const char* AP_PASS = "12345678";

WebServer server(80);

String htmlEscape(const String& s) {
  String out;
  out.reserve(s.length());
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '&') out += "&amp;";
    else if (c == '<') out += "&lt;";
    else if (c == '>') out += "&gt;";
    else if (c == '"') out += "&quot;";
    else if (c == '\'') out += "&#39;";
    else out += c;
  }
  return out;
}

void handleRoot() {
  int n = WiFi.scanNetworks();
  String page = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>"
                "<title>ESP32 Wi-Fi Setup</title></head><body style='font-family:sans-serif;max-width:420px;margin:24px auto;padding:0 16px'>"
                "<h2>Wi-Fi Setup</h2><form method='POST' action='/connect'>"
                "<label>Network:<br><select name='ssid' style='width:100%;padding:8px;margin:6px 0 12px'>";
  for (int i = 0; i < n; i++) {
    String ssid = htmlEscape(WiFi.SSID(i));
    page += "<option value='" + ssid + "'>" + ssid + " (" + String(WiFi.RSSI(i)) + " dBm)</option>";
  }
  page += "</select></label><br>"
          "<label>Password:<br><input type='password' name='pass' style='width:100%;padding:8px;margin:6px 0 12px'></label><br>"
          "<button type='submit' style='padding:10px 16px;width:100%'>Connect</button></form>"
          "<p><a href='/'>Rescan</a></p></body></html>";
  server.send(200, "text/html", page);
}

void handleConnect() {
  String ssid = server.arg("ssid");
  String pass = server.arg("pass");
  WiFi.begin(ssid.c_str(), pass.c_str());

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    delay(250);
  }

  if (WiFi.status() == WL_CONNECTED) {
    String ip = WiFi.localIP().toString();
    Serial.println("Connected to " + ssid + ", IP: " + ip);
    server.send(200, "text/html", "<p>Connected to <b>" + htmlEscape(ssid) + "</b>. IP: " + ip + "</p><p><a href='/'>Back</a></p>");
  } else {
    Serial.println("Failed to connect to " + ssid);
    server.send(200, "text/html", "<p>Failed to connect to <b>" + htmlEscape(ssid) + "</b>.</p><p><a href='/'>Try again</a></p>");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("AP started: ");
  Serial.print(AP_SSID);
  Serial.print(" IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/connect", HTTP_POST, handleConnect);
  server.begin();
}

void loop() {
  server.handleClient();
}
