#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* ssid     = "185";
const char* password = "88223834";
const char* server   = "http://192.168.0.145:5000";

#define greenLED  D4
#define redLED    D2
#define sosButton D5

bool lastButton = HIGH;
unsigned long lastBounce = 0;
unsigned long prevBlink  = 0;
bool blinkState = false;
bool sosActive  = false;

void connectWiFi() {
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) { delay(500); }
    Serial.println("WiFi OK: " + WiFi.localIP().toString());
}

void sendSOS() {
    if (WiFi.status() != WL_CONNECTED) return;
    WiFiClient client;
    HTTPClient http;
    http.begin(client, String(server) + "/api/incidents");
    http.addHeader("Content-Type", "application/json");
    int code = http.POST("{}");
    Serial.println("[POST] " + String(code));
    http.end();
}

void updateLEDs() {
    if (!sosActive) {
        digitalWrite(greenLED, HIGH);
        digitalWrite(redLED,   LOW);
    } else {
        digitalWrite(greenLED, LOW);
        if (millis() - prevBlink >= 300) {
            prevBlink  = millis();
            blinkState = !blinkState;
            digitalWrite(redLED, blinkState ? HIGH : LOW);
        }
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(redLED,    OUTPUT);
    pinMode(greenLED,  OUTPUT);
    pinMode(sosButton, INPUT_PULLUP);
    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED,   LOW);
    connectWiFi();
}

void loop() {
    if (WiFi.status() != WL_CONNECTED) connectWiFi();

    bool btn = digitalRead(sosButton);
    if (btn == LOW && lastButton == HIGH && millis() - lastBounce > 1000) {
        lastBounce = millis();
        sosActive  = true;
        Serial.println("[BTN] SOS!");
        sendSOS();
    }
    lastButton = btn;

    updateLEDs();
}