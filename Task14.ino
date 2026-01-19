#include <M5Unified.h>
#include <WiFi.h>
#include <HTTPClient.h>

// ================== CONFIG ==================
const char* ssid = "caffeine";
const char* password = "abc12345";

String telemetryUrl = "http://10.77.104.47:5000/telemetry";
String weightsUrl   = "http://10.77.104.47:5000/weights";

// ============ CLOUD MODEL PARAMS ============
float cloudMean = 0.0;
float cloudStd  = 1.0;

unsigned long lastFetch = 0;
const unsigned long FETCH_INTERVAL = 1000;

// ===========================================

void fetchWeights() {
  HTTPClient http;
  http.begin(weightsUrl);

  int code = http.GET();
  M5.Display.println("GET: " + String(code));

  if (code == 200) {
    String payload = http.getString();

    int meanIdx = payload.indexOf("\"mean\":");
    int stdIdx  = payload.indexOf("\"std\":");

    if (meanIdx >= 0 && stdIdx >= 0) {
      cloudMean = payload.substring(
        meanIdx + 7,
        payload.indexOf(",", meanIdx)
      ).toFloat();

      cloudStd = payload.substring(
        stdIdx + 6,
        payload.indexOf(",", stdIdx)
      ).toFloat();

      M5.Display.println("Model Updated");
      M5.Display.println("Mean: " + String(cloudMean, 2));
      M5.Display.println("Std : " + String(cloudStd, 2));
    }
  }

  http.end();
}

void setup() {
  M5.begin();
  M5.Display.clear();

  WiFi.begin(ssid, password);
  M5.Display.println("Connecting WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    M5.Display.print(".");
  }

  M5.Display.println("");
  M5.Display.println("WiFi Connected");
  M5.Display.println(WiFi.localIP());
}

void loop() {
  float rawValue = random(0, 100);

  // Prevent divide-by-zero
  float normValue = rawValue;
  if (cloudStd > 0.0001) {
    normValue = (rawValue - cloudMean) / cloudStd;
  }

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(telemetryUrl);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"value\":" + String(normValue, 4) + "}";

    int code = http.POST(payload);

    M5.Display.println("Raw : " + String(rawValue, 2));
    M5.Display.println("Norm: " + String(normValue, 2));
    M5.Display.println("POST: " + String(code));
    M5.Display.println("----");

    http.end();
  }

  // Fetch cloud model periodically
  if (millis() - lastFetch > FETCH_INTERVAL) {
    fetchWeights();
    lastFetch = millis();
  }

  delay(1000);
}