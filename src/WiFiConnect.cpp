
#include <Arduino.h>
#include <WiFi.h>
#include "WiFiConnect.h"

#define WIFI_SSID       "666"
#define WIFI_PASSWD     "aa12345678"

void WiFi_Init() {
  Serial.println("connecting WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print("."); 
  }
  Serial.println("\nWiFi connect success!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP()); 
}

bool WiFi_IsConnected() {
  return WiFi.status() == WL_CONNECTED;
}