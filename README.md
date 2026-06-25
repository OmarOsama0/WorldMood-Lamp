# WorldMood-Lamp
An ESP32-powered RGB lamp that reflects global news sentiment in real time using the GDELT Project API.
🌍 WorldMood Lamp


A physical RGB lamp that reflects the emotional tone of global news in real time — powered by the GDELT Project API and an ESP32 microcontroller.




What It Does

The WorldMood Lamp queries the GDELT Project — a real-time index that monitors news media across the world and assigns sentiment tone scores to events as they unfold. Every 60 seconds, the lamp fetches the latest global tone value and maps it to a color:

ToneColorPositive news🟢 GreenNeutral / ambiguous⚪ WhiteNegative news🔴 Red

Transitions between colors are smoothly interpolated over 50 steps, so the lamp gently shifts rather than snapping between states.


How It Works


The ESP32 connects to Wi-Fi and sends a GET request to the GDELT timeline tone endpoint
The JSON response contains a time-series of tone values aggregated across global news
The firmware extracts the most recent data point from the timeline
A ±0.05 neutral dead-zone filters out noise — small fluctuations near zero don't trigger a color change
The tone value is mapped to an RGB gradient and written to the LED via PWM



Hardware


ESP32 development board
Common-cathode RGB LED
3× resistors (appropriate for your LED specs)
Jumper wires + breadboard


Pin mapping:

ColorGPIORed18Green19Blue21


Software & Dependencies


Arduino IDE with ESP32 board support
ArduinoJson — JSON parsing
WiFi.h and HTTPClient.h — included with ESP32 Arduino core



Setup


Clone the repo
Open the .ino file in Arduino IDE
Fill in your credentials:


cppconst char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";


Select your ESP32 board and COM port
Upload and open the Serial Monitor at 115200 baud to watch it connect and pull data



API

This project uses the GDELT Doc 2.0 API — specifically the timelinetone mode, which returns a time series of average news tone over the past 24 hours.

Endpoint used:

http://api.gdeltproject.org/api/v2/doc/doc?query=trending&mode=timelinetone&timespan=1d&format=json

GDELT is free and requires no API key.


Color Mapping Logic

tone > +0.05  →  white fades to green  (more positive = more saturated green)
tone < -0.05  →  white fades to red    (more negative = more saturated red)
|tone| ≤ 0.05 →  white                 (neutral dead-zone)

The dead-zone prevents the lamp from reacting to negligible tone swings that don't represent a meaningful shift in global sentiment.


Notes


The GDELT API is HTTP only (no HTTPS), which is why WiFiClient is used instead of WiFiClientSecure
JSON document is allocated at 40KB to accommodate the full timeline payload
Tone values from GDELT typically range from roughly -10 to +10; the mapping clamps and normalizes them to [0, 1] for the RGB calculation



License

MIT
