#include <WiFi.h>
#include <WebServer.h>

#define LED 2

const char* ssid = "ESP32_LED";
const char* password = "12345678";

WebServer server(80);

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);

  WiFi.softAP(ssid, password);

  server.on("/", []() {
    server.send(200, "text/html",
      "<h1>ESP32 LED Control</h1>"
      "<a href='/on'><button>LED ON</button></a>"
      "<a href='/off'><button>LED OFF</button></a>");
  });

  server.on("/on", []() {
    digitalWrite(LED, HIGH);
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.on("/off", []() {
    digitalWrite(LED, LOW);
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}