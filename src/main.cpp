#include <Arduino.h>
#include <WiFi.h>
#include "EnvironmentSensor.h"
#include "WiFiConnect.h"
#include "MQTTConnect.h"
#include "MySerial.h"
#include "CloudControl.h"

#define LED_PIN 2

WiFiClient espClient;
static unsigned long lastTime = 0;

void setup() {
  MySerial_Init();
  WiFi_Init();
  MQTT_Init();
  EnvironmentSensor_Init();
  // pinMode(LED_PIN, OUTPUT);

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
  // 检查是否有云端指令需要下发给 STM32
    if (need_send_buzzer_cmd) {
        need_send_buzzer_cmd = false; // 清除标志位
        
        uint8_t cmdFrame[4] = {0xBB, 0x66, (uint8_t)(buzzer_state ? 0x01 : 0x00), 0xFE};
        Serial_STM.write(cmdFrame, 4);
        Serial_STM.flush(); 
        Serial.println("已向 STM32 发送蜂鸣器指令");
    }

  // 检查是否有报警指令
    static bool last_alarm_state = false;
    bool current_alarm = Check_STM_Alarm();
    
    if (current_alarm != last_alarm_state) {
        last_alarm_state = current_alarm;
        
        // 触发报警变化，上报给 OneNet
        char buf[64];
        if (current_alarm) {
            sprintf(buf, "{\"id\":\"alarm\",\"version\":\"1.0\",\"params\":{\"alarm\":{\"value\":true}}}");
        } else {
            sprintf(buf, "{\"id\":\"alarm\",\"version\":\"1.0\",\"params\":{\"alarm\":{\"value\":false}}}");
        }
        MQTT_SendAttributes(buf);
        Serial.println("报警状态已上报云端");
    }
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