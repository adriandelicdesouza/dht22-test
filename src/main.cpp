#include <Arduino.h>
#include <DHT.h>
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include "secrets.h"
#include "web_page.h"

#ifndef DHT_PIN
#define DHT_PIN 4
#endif
#ifndef DHT_TYPE
#define DHT_TYPE DHT22
#endif

static DHT dht(DHT_PIN, DHT_TYPE);
static WebServer server(80);

// Latest reading, shared between the sensor loop and the web handlers
static float lastTempC = NAN;
static float lastHumidity = NAN;
static unsigned long lastReadMs = 0;
static unsigned long lastUploadMs = 0;
static const unsigned long READ_INTERVAL_MS = 2000;     // DHT22 allows at most one read per 2 s
static const unsigned long UPLOAD_INTERVAL_MS = 10000;  // send to hardware.delicsouza.com every 10 s

static void readSensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    Serial.println("ERROR: failed to read from DHT22");
    return;
  }
  lastHumidity = h;
  lastTempC = t;
  lastReadMs = millis();
  Serial.printf("Temp: %.1f C  Humidity: %.1f %%\n", t, h);
}

// POSTs the latest reading as JSON to the site. Skipped if no reading yet.
static void uploadReading() {
  if (isnan(lastTempC) || WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.begin(HUB_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-API-Key", HUB_API_KEY);

  String body = "{\"tempC\":" + String(lastTempC, 1) +
                ",\"humidity\":" + String(lastHumidity, 1) + "}";
  int code = http.POST(body);
  if (code != 200 && code != 201) {
    Serial.printf("Upload failed, HTTP %d\n", code);
  }
  http.end();
}

static void handleRoot() {
  server.send_P(200, "text/html", WEB_PAGE);
}

static void handleData() {
  // Returns JSON; null when no valid reading has been taken yet
  String json = "{";
  if (isnan(lastTempC)) {
    json += "\"tempC\":null,\"humidity\":null";
  } else {
    json += "\"tempC\":" + String(lastTempC, 1) + ",";
    json += "\"humidity\":" + String(lastHumidity, 1);
  }
  json += ",\"ageMs\":" + String(millis() - lastReadMs) + "}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  delay(1500);  // DHT22 needs ~2 s after power-up before the first read
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Open http://");
  Serial.print(WiFi.localIP());
  Serial.println(" in a browser");

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastReadMs >= READ_INTERVAL_MS || lastReadMs == 0) {
    readSensor();
    if (lastReadMs == 0) lastReadMs = millis();  // avoid retrying every loop before first success
  }

  if (millis() - lastUploadMs >= UPLOAD_INTERVAL_MS) {
    uploadReading();
    lastUploadMs = millis();
  }
}
