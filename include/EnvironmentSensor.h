#ifndef ENVIRONMENTSENSOR_H
#define ENVIRONMENTSENSOR_H

// 使用结构体打包所有环境数据
struct EnvData {
  float temperature;
  float humidity;
  float pressure;
};

void EnvironmentSensor_Init(void);
EnvData EnvironmentSensor_Read();

#endif