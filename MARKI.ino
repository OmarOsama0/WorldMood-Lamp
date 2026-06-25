#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "WIFI_PASSWORD";

// GDELT API URL for trending tone
const char* API_URL = "http://api.gdeltproject.org/api/v2/doc/doc?query=trending&mode=timelinetone&timespan=1d&format=json";

// RGB LED pins (PWM capable pins on ESP32)
const int RED_PIN   = 18;
const int GREEN_PIN = 19;
const int BLUE_PIN  = 21;

// Store current LED color for smooth transitions
int currentR = 255, currentG = 255, currentB = 255;

WiFiClient client;

void setup() {
  Serial.begin(115200);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  // Start with white (neutral)
  analogWrite(RED_PIN, 255);
  analogWrite(GREEN_PIN, 255);
  analogWrite(BLUE_PIN, 255);

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

// Smooth color fade
void setColor(int r, int g, int b, int steps = 50, int delayTime = 20) {
  for (int i = 0; i <= steps; i++) {
    int rr = currentR + (r - currentR) * i / steps;
    int gg = currentG + (g - currentG) * i / steps;
    int bb = currentB + (b - currentB) * i / steps;

    analogWrite(RED_PIN, rr);
    analogWrite(GREEN_PIN, gg);
    analogWrite(BLUE_PIN, bb);

    delay(delayTime);
  }
  currentR = r;
  currentG = g;
  currentB = b;
}

// Map tone value to RGB gradient
void displayTone(float tone) {
  int r, g, b;

  if (tone > 0.05) {
    // Positive → white → green
    r = 255 - (int)(255 * min(tone, 1.0f));
    g = 255;
    b = 255 - (int)(255 * min(tone, 1.0f));
  } else if (tone < -0.05) {
    // Negative → white → red
    r = 255;
    g = 255 - (int)(255 * min(abs(tone), 1.0f));
    b = 255 - (int)(255 * min(abs(tone), 1.0f));
  } else {
    // Neutral → white
    r = 255; g = 255; b = 255;
  }

  setColor(r, g, b);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(client, API_URL);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.printf("HTTP code: %d\n", httpCode);

      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        Serial.println("Got payload!");

        DynamicJsonDocument doc(40 * 1024);
        DeserializationError error = deserializeJson(doc, payload);

        if (!error) {
          JsonArray timeline = doc["timeline"];
          if (!timeline.isNull()) {
            JsonObject series = timeline[0];
            JsonArray data = series["data"];

            if (data.size() > 0) {
              JsonObject latest = data[data.size() - 1];
              const char* date = latest["date"];
              float value = latest["value"];

              Serial.printf("Latest date: %s, Tone: %.3f\n", date, value);

              displayTone(value);
            }
          }
        } else {
          Serial.print("JSON parse error: ");
          Serial.println(error.c_str());
          // Error = blue
          setColor(0, 0, 255);
        }
      }
    } else {
      Serial.printf("HTTP error: %d\n", httpCode);
      // Error = blue
      setColor(0, 0, 255);
    }

    http.end();
  }

  delay(60000); // Refresh every 1 minute
}
