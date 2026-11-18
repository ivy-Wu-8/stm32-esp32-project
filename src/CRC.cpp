#include <Arduino.h>
#include "CRC.h"

uint16_t calculateCRC16(uint8_t *data, uint16_t length){
  uint16_t crc = 0xFFFF; // 初始值
  for (uint16_t i = 0; i < length; i++) {
    crc ^= (uint16_t)data[i] << 8; // 把数据塞到高 8 位
    for (uint8_t j = 0; j < 8; j++) {
      if (crc & 0x8000) {
        crc = (crc << 1) ^ 0x8005; // 左移 1 位，然后跟 0x8005 异或
      } 
      else
      {
        crc = crc << 1; //左移 1 位
      }
    }
  }
  return crc;
}