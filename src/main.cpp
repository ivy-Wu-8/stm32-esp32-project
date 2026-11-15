#include <Arduino.h>
#include "WiFiConnect.h"
#include "MySerial.h"
#include "EnvironmentSensor.h"

#define LED_PIN 2

void setup() {
  MySerial_Init();
  WiFi_Init();
  EnvironmentSensor_Init();
  pinMode(LED_PIN, OUTPUT);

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

  static unsigned long lastTime = 0;
  
  // 每 2 秒读一次并发送
  if (millis() - lastTime > 2000) {
    lastTime = millis();
    
    EnvData env = EnvironmentSensor_Read();

    MySerial_SendData(env.temperature, env.humidity, env.pressure);
  }
}