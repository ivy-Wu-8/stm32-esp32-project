#include <Arduino.h>
#include <AHT20.h>
#include <Wire.h>
#include "AHT20Sensor.h"

#define I2C_SDA 21
#define I2C_SCL 22

AHT20 aht20;

void AHT20Sensor_Init(void){
  Wire.begin(I2C_SDA,I2C_SCL); // 初始化I2C总线
  
  if (aht20.begin() == false)
  {
    Serial.println("AHT20 not detected. Please check wiring. Freezing.");
    while (1);
  }
  Serial.println("AHT20 acknowledged.");
}

float AHT20Sensor_GetTemp(void){
  return aht20.getTemperature();
}

float AHT20Sensor_GetHumi(void){
  return aht20.getHumidity();
}

   
    
