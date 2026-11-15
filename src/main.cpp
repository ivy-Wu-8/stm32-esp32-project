#include <Arduino.h>
#include "WiFiConnect.h"

#define LED_PIN 2
#define RXD1 17 // ESP32接收引脚，接STM32的TX
#define TXD1 16 // ESP32发送引脚，接STM32的RX

// 创建一个新的硬件串口对象，使用 UART1
HardwareSerial Serial_STM(1); 

void setup() {
  WiFi_Init();
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200); // 这个依然走 USB，用于电脑打印日志
  Serial_STM.begin(115200, SERIAL_8N1, RXD1, TXD1); // 这个走物理引脚，用于和STM32通信
}

void loop() {
  // 监听串口0 (即IO16接收的数据)
  if (Serial_STM.available() > 0) {
    String data = Serial_STM.readStringUntil('\n'); 
    data.trim(); // 去除首尾空白符
    
    if (data.length() > 0) {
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
}