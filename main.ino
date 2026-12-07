#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Public test endpoint (or replace with your webhook/server URL)
const char* serverUrl = "https://httpbin.org/post";

const unsigned long sendIntervalMs = 5000; // Har 5 second mein data bhejne ke liye
unsigned long lastSendTime = 0;

void connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  unsigned long startAttempt = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 15000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWi-Fi connection failed. Will retry...");
  }
}

void sendDeviceTelemetry() {
  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
    return;
  }

  HTTPClient http;
  http.begin(serverUrl);
  http.addHeader("Content-Type", "application/json");

  // Sample device data (e.g., simulated sensor + uptime)
  int simulatedSensorValue = random(20, 35);
  String payload = "{\"device\":\"esp32-node-01\",\"temp_c\":" + String(simulatedSensorValue) +
                   ",\"uptime_ms\":" + String(millis()) + "}";

  int httpResponseCode = http.POST(payload);

  if (httpResponseCode > 0) {
    Serial.print("Data sent! HTTP Response: ");
    Serial.println(httpResponseCode);
  } else {
    Serial.print("Send error: ");
    Serial.println(http.errorToString(httpResponseCode));
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(500);
  connectToWiFi();
}

void loop() {
  unsigned long now = millis();

  if (now - lastSendTime >= sendIntervalMs) {
    lastSendTime = now;
    sendDeviceTelemetry();
  }
}
