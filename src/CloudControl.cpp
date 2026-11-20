#include "CloudControl.h"
#include "MQTTConnect.h"
#include "MySerial.h"
#include <ArduinoJson.h>
#include <PubSubClient.h>

volatile bool need_send_buzzer_cmd = false;
volatile bool buzzer_state = false;

void Cloud_Callback(char* topic, byte* payload, unsigned int length) {
  // 将 OneNet 下发的 payload 转换为字符串
  String jsonStr = "";
  for (int i = 0; i < length; i++) {
    jsonStr += (char)payload[i];
  }
  Serial.println("收到云端指令: " + jsonStr);

  // 解析 JSON
  DynamicJsonDocument doc(256);
  DeserializationError error = deserializeJson(doc, jsonStr);

  if (error) {
    Serial.println("JSON 解析失败！");
    return;
  }

  if (doc.containsKey("params")) {
    JsonObject params = doc["params"];
    
    if (params.containsKey("buzzer")) {
      need_send_buzzer_cmd = true;
      buzzer_state = params["buzzer"];
      
      if (buzzer_state) {
        Serial.println("收到指令：开启蜂鸣器"); 
      } else {
        Serial.println("收到指令：关闭蜂鸣器"); 
        need_send_buzzer_cmd = true;
      }
    }
  }

  // ==================== 给云端回复 ACK ====================
  // 从下发的 JSON 中提取 ID
  String msgId = doc["id"].as<String>();
  
  // 拼接回复的主题 (把 set 改成 set_reply)
  String replyTopic = String(topic) + "_reply";
  
  // 拼接回复的内容：原样带回 id 和 code 200
  String replyPayload = "{\"id\":\"" + msgId + "\",\"code\":200,\"msg\":\"success\"}";
  
  // 发送给云端
  extern PubSubClient client; // 引用全局 client
  client.publish(replyTopic.c_str(), replyPayload.c_str());
  
  Serial.println("已回复云端确认: " + replyPayload);
}