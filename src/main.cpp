#include <Arduino.h>
#include "WiFiConnect.h"
#include "MySerial.h"
#include "AHT20Sensor.h"

#define LED_PIN 2

void setup() {
  MySerial_Init();
  WiFi_Init();
  AHT20Sensor_Init();
  pinMode(LED_PIN, OUTPUT);

  float temperature = AHT20Sensor_GetTemp();
  float humidity = AHT20Sensor_GetHumi();
  Serial.print("Temperature: ");
  Serial.print(temperature, 2);
  Serial.print(" C\t");
  Serial.print("Humidity: ");
  Serial.print(humidity, 2);
  Serial.print("% RH");
}

void loop() {
  // String data = MySerial_GetData();
  // if (data != "") {
  //   Serial.print("收到STM32数据: ");
  //   Serial.println(data);

  //   if (data == "led_on") {
  //     digitalWrite(LED_PIN, HIGH); 
  //     Serial.println("LED亮");
  //   } 
  //   else if (data == "led_off") {
  //     digitalWrite(LED_PIN, LOW); 
  //     Serial.println("LED灭");
  //   } 
  // }
  
}