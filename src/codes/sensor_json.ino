#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Nimna_ESP32_AP";
const char* password = "12345678";

WebServer server(80);

void handleRoot() {

  int humidity = random(50, 99);
  float temperature = random(250, 350) / 10.0;

  String json = "{";
  json += "\"id\": \"G5\",";
  json += "\"timestamp\": \"2026-05-23 11:53:34\",";
  json += "\"temperature\": 28.5,";
  json += "\"humidity\": 65,";
  json += "\"flags\" : {";
  json += "\"batteyLow\": true,";
  json += "\"motionDetected\": false,";
  json += "\"relayOn\": true,";
  json += "\"sensorError\": false,";
  json += "\"maintenanceMode\": true";
  json += "}";
  json += "}";

  server.send(200, "application/json", json);
  
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  // Set ESP32 to Access Point mode
  WiFi.softAP(ssid, password);

  Serial.println("Access Point Started");
  Serial.println("IP Address: ");
  Serial.println(WiFi.softAPIP()); //  usually 192.168.4.1

  // Define route for the rootpage
  server.on("/", handleRoot);

  server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:

  server.handleClient(); // Listen for incoming requests
}

