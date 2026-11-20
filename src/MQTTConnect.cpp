#include "MQTTConnect.h"
#include <WiFiClient.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

extern WiFiClient espClient;
PubSubClient client(espClient);

// OneNet 的 MQTT 服务器地址
#define ONENET_SERVER "mqtts.heclouds.com"
#define ONENET_PORT   1883
#define DEVICE_ID    "Node_01"
#define PRODUCT_ID   "6jLhS7XB3v"
#define AUTH_TOKEN   "version=2018-10-31&res=products%2F6jLhS7XB3v%2Fdevices%2FNode_01&et=1797757972&method=md5&sign=n5XBGZmG576bRFwZ3ncPQA%3D%3D"
// OneNet 上/下行主题
#define TOPIC_UP        "$sys/" PRODUCT_ID "/" DEVICE_ID "/thing/property/post"
#define TOPIC_DOWN      "$sys/" PRODUCT_ID "/" DEVICE_ID "/thing/property/set"

// 外部引用回调函数
extern void Cloud_Callback(char* topic, byte* payload, unsigned int length);

void MQTT_Init() {
  client.setServer(ONENET_SERVER, ONENET_PORT);
  client.setCallback(Cloud_Callback);
}

void MQTT_Loop() {
  if (!client.connected()) {
    // OneNet 鉴权：ClientID填设备ID，用户名填产品ID，密码填Token
    if (client.connect(DEVICE_ID, PRODUCT_ID, AUTH_TOKEN)) {
      Serial.println("OneNet MQTT 连接成功!");
      client.subscribe(TOPIC_DOWN); // 订阅云端下发指令
    } else {
      Serial.printf("连接失败, rc=%d, 3秒后重试\n", client.state());
      delay(3000);
    }
  }
  client.loop();
}

// 发送数据到 OneNet
void MQTT_SendAttributes(const char* json) {
  client.publish(TOPIC_UP, json);
  Serial.println("上报数据: " + String(json));
}