#include <Arduino.h>
#include <WiFi.h>
#include "EnvironmentSensor.h"
#include "WiFiConnect.h"
#include "MQTTConnect.h"
#include "MySerial.h"

#define LED_PIN 2

WiFiClient espClient;
static unsigned long lastTime = 0;

void setup() {
  MySerial_Init();
  WiFi_Init();
  MQTT_Init();
  EnvironmentSensor_Init();
  pinMode(LED_PIN, OUTPUT);

}

void loop() {
  MQTT_Loop();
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
  
  // 每3秒读一次并发送
  if (millis() - lastTime > 3000) {
    lastTime = millis();
    
    EnvData env = EnvironmentSensor_Read();

    char buf[128];
    sprintf(buf, "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{\"temperature\":{\"value\":%.2f},\"humidity\":{\"value\":%.2f},\"pressure\":{\"value\":%.2f}}}", 
            env.temperature, env.humidity, env.pressure);
    MQTT_SendAttributes(buf);

    MySerial_SendData(env.temperature, env.humidity, env.pressure);
  }
}