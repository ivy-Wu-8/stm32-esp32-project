#include <Arduino.h>
#include "MySerial.h"

#define RXD1 17 // RX
#define TXD1 16 // TX

// 定义硬件串口对象，使用 UART1
HardwareSerial Serial_STM(1);

// 初始化串口
void MySerial_Init(void) {
  Serial.begin(115200); // 主串口，用于调试
  Serial_STM.begin(115200, SERIAL_8N1, RXD1, TXD1); // 初始化 UART1
}

// 返回串口数据
String MySerial_GetData(void) {
  if (Serial_STM.available() > 0) {
    String Serial_data = Serial_STM.readStringUntil('\n');
    Serial_data.trim(); // 去除首尾空白符
    return Serial_data;
  }
  return "";
}