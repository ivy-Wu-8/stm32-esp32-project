#include <Arduino.h>
#include "WiFiConnect.h"
#include "MySerial.h"

#define LED_PIN 2

void setup() {
  Serial_Init();
  WiFi_Init();
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  String data = Serial_GetData();
  if (data != "") {
    Serial.print("收到STM32数据: ");
    Serial.println(data);

    if (data == "led_on") {
      digitalWrite(LED_PIN, HIGH); 
      Serial.println("LED亮");
    } 
    else if (data == "led_off") {
      digitalWrite(LED_PIN, LOW); 
      Serial.println("LED灭");
    } 
  }
}