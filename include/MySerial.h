#ifndef MYSERIAL_H
#define MYSERIAL_H

// 定义硬件串口对象
extern HardwareSerial Serial_STM;

// 初始化串口函数
void MySerial_Init(void);

// 返回串口数据的函数
String MySerial_GetData(void);

//发送温湿度气压数据的函数
void MySerial_SendData(float temperature,float humidity,float pressure);

bool Check_STM_Alarm();

#endif