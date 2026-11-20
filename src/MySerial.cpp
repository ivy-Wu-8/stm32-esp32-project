#include <Arduino.h>
#include "MySerial.h"
#include "CRC.h"

#define RXD1 17 // RX
#define TXD1 16 // TX

uint8_t frame[14];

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

void MySerial_SendData(float temperature,float humidity,float pressure){
  int16_t temp_int = (int16_t)(temperature * 100);
  int16_t humi_int = (int16_t)(humidity * 100);
  int32_t press_int = (int32_t)(pressure * 100); 

  frame[0] = 0xAA; // 帧头
  frame[1] = 0x55; // 帧头
  frame[2] = 0x0B; // 长度 (8字节数据+2字节CRC+帧尾)
  
  // 温度
  frame[3] = (temp_int >> 8) & 0xFF;
  frame[4] = temp_int & 0xFF;
  
  // 湿度
  frame[5] = (humi_int >> 8) & 0xFF;
  frame[6] = humi_int & 0xFF;

  // 气压 (32位，4个字节)
  frame[7] = (press_int >> 24) & 0xFF;
  frame[8] = (press_int >> 16) & 0xFF;
  frame[9] = (press_int >> 8) & 0xFF;
  frame[10] = press_int & 0xFF;

  uint16_t crc = calculateCRC16(frame,11);
  frame[11] = (crc >> 8) & 0xFF; // CRC高字节
  frame[12] = crc & 0xFF; // CRC低字节
  frame[13] = 0xA5; // 帧尾

  Serial_STM.write(frame, sizeof(frame)); // 发送数据帧
  Serial_STM.flush(); 
}

bool Check_STM_Alarm() {
    if (Serial_STM.available() >= 4) {
        uint8_t buf[4];
        // 读取 4 个字节（不阻塞）
        Serial_STM.readBytes(buf, 4);
        
        // 判断是不是报警帧 CC 33
        if (buf[0] == 0xCC && buf[1] == 0x33 && buf[3] == 0xFE) {
            if (buf[2] == 0x01) return true; // 触发报警
            if (buf[2] == 0x00) return false; // 解除报警
        }
    }
    return false; // 没收到报警帧
}