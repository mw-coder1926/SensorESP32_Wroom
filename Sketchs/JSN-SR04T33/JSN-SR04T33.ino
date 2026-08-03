#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// Import secrets from git-ignored header
#include "secrets.h"

// --- Hardware Pins & Device Config ---
#define SENSOR_RX 16
#define SENSOR_TX 5
const char* DEVICE_ID = "esp32_jsn_sr04t_01";

// --- Timing and State ---
String jwtAccessToken = "";
unsigned long tokenObtainedTime = 0;
const unsigned long TOKEN_REFRESH_INTERVAL = 3000000; // Refresh token every 50 mins

unsigned long lastIngestTime = 0;
const unsigned long INGEST_INTERVAL = 30000; // Post data every 30 seconds

HardwareSerial SensorSerial(2); // Use UART2
unsigned long lastReconnectAttempt = 0;
int wifiReconnectCount = 0;

// --- Helper: Read Distance from JSN-SR04T (Mode 2 UART) ---
int requestDistance() {
  uint8_t buffer[4];

  // Flush any lingering noise from UART buffer
  while(SensorSerial.available()) SensorSerial.read();

  // Send query command 0x55
  SensorSerial.write(0x55);

  unsigned long start = millis();
  while (SensorSerial.available() < 4 && millis() - start < 100) {
    delay(1);
  }

  if (SensorSerial.available() < 4) {
    Serial.println("[SENSOR] Timeout waiting for response");
    return -1;
  }

  SensorSerial.readBytes(buffer, 4);

  // Validate start byte and checksum
  if (buffer[0] != 0xFF) return -1;
  
  uint8_t checksum = buffer[0] + buffer[1] + buffer[2];
  if (checksum != buffer[3]) {
    Serial.println("[SENSOR] Checksum error");
    return -1;
  }

  int distance = (buffer[1] << 8) + buffer[2];
  if (distance == 0) return -1; // Out of range

  return distance;
}

// --- Supabase: Login to get JWT Token ---
bool authenticateDevice() {
  if (WiFi.status() != WL_CONNECTED) return false;

  WiFiClientSecure client;
  client.setInsecure(); // Skip SSL cert verification for simplicity

  HTTPClient http;
  String authUrl = String(SUPABASE_URL) + "/auth/v1/token?grant_type=password";

  http.begin(client, authUrl);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("apikey",  SUPABASE_PUBLISHABLE_KEY);

  StaticJsonDocument<200> doc;
  doc["email"] = DEVICE_EMAIL;
  doc["password"] = DEVICE_PASSWORD;
  String requestBody;
  serializeJson(doc, requestBody);

  int httpCode = http.POST(requestBody);

  if (httpCode == HTTP_CODE_OK) {
    String response = http.getString();
    StaticJsonDocument<1024> responseDoc;
    deserializeJson(responseDoc, response);

    jwtAccessToken = responseDoc["access_token"].as<String>();
    tokenObtainedTime = millis();
    Serial.println("[SUPABASE AUTH] Logged in! JWT acquired.");
    http.end();
    return true;
  } else {
    Serial.printf("[SUPABASE AUTH] Login failed (HTTP %d)\n", httpCode);
    http.end();
    return false;
  }
}

// --- Supabase: Push Reading + Diagnostics to Table ---
bool pushToSupabase(int distance) {
  if (WiFi.status() != WL_CONNECTED) return false;

  // Refresh auth token if empty or > 50 minutes old
  if (jwtAccessToken.length() == 0 || (millis() - tokenObtainedTime > TOKEN_REFRESH_INTERVAL)) {
    if (!authenticateDevice()) return false;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  String endpoint = String(SUPABASE_URL) + "/rest/v1/sensor_readings";

  http.begin(client, endpoint);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("apikey",  SUPABASE_PUBLISHABLE_KEY);
  http.addHeader("Authorization", "Bearer " + jwtAccessToken);

  // Build full payload with debugging metrics inside 'data'
  StaticJsonDocument<384> doc;
  doc["device_id"] = DEVICE_ID;

  JsonObject dataObj = doc.createNestedObject("data");
  dataObj["status"]           = (distance < 0) ? "error" : "ok";
  dataObj["distance_mm"]     = distance;
  dataObj["distance_cm"]     = (distance > 0) ? (distance / 10.0) : -1.0;
  dataObj["ip"]              = WiFi.localIP().toString();
  dataObj["timestamp_ms"]    = millis();
  dataObj["wifi_reconnects"] = wifiReconnectCount;

  String requestBody;
  serializeJson(doc, requestBody);

  int httpCode = http.POST(requestBody);
  http.end();

  if (httpCode == 201 || httpCode == 200) {
    float cm = (distance > 0) ? (distance / 10.0) : -1.0;
    Serial.printf("[SUCCESS] Ingested: %.2f cm | IP: %s | Reconnects: %d (HTTP %d)\n", 
                  cm, WiFi.localIP().toString().c_str(), wifiReconnectCount, httpCode);
    return true;
  } else {
    Serial.printf("[ERROR] Ingestion failed (HTTP %d)\n", httpCode);
    return false;
  }
}

// --- WiFi Reconnect Helper ---
void ensureWiFiConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  unsigned long now = millis();
  if (now - lastReconnectAttempt > 10000) {
    Serial.println("WiFi disconnected. Reconnecting...");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    lastReconnectAttempt = now;
    wifiReconnectCount++;
  }
}

void setup() {
  Serial.begin(115200);
  SensorSerial.begin(9600, SERIAL_8N1, SENSOR_RX, SENSOR_TX);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  // Authenticate on boot
  authenticateDevice();
}

void loop() {
  ensureWiFiConnected();

  // Push reading every 30 seconds
  unsigned long currentMillis = millis();
  if (currentMillis - lastIngestTime >= INGEST_INTERVAL) {
    lastIngestTime = currentMillis;

    int distance = requestDistance();
    pushToSupabase(distance);
  }
}