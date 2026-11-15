#include <Arduino.h>
#include <AHT20.h>
#include <Adafruit_BMP280.h>
#include <Wire.h>
#include "EnvironmentSensor.h"

#define I2C_SDA 21
#define I2C_SCL 22

AHT20 aht20;
Adafruit_BMP280 bmp;

void EnvironmentSensor_Init(void){
  Wire.begin(I2C_SDA,I2C_SCL); // 初始化I2C总线
  
  if (aht20.begin() == false)
  {
    Serial.println("AHT20 not detected. Please check wiring.");
    while (1);
  }
  Serial.println("AHT20 acknowledged.");

  if (bmp.begin(0x77) == false) {
    Serial.println("BMP280 not detected.Please check wiring. ");
    while (1);
  }
  Serial.println("BMP280 acknowledged at 0x76.");
  

  // 配置 BMP280 的采样参数
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     
                  Adafruit_BMP280::SAMPLING_X2,     
                  Adafruit_BMP280::SAMPLING_X16,    
                  Adafruit_BMP280::FILTER_X16,      
                  Adafruit_BMP280::STANDBY_MS_500); 

}

EnvData EnvironmentSensor_Read() {
  EnvData data;
  
  // 读取 AHT20
  data.temperature = aht20.getTemperature();
  data.humidity = aht20.getHumidity();
  
  // 读取 BMP280 (除以 100 转为 hPa)
  data.pressure = bmp.readPressure() / 100.0F;

  return data;
}