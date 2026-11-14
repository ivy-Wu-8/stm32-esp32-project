#include <Arduino.h>
#include <WiFi.h> 

#define LED_PIN 2

// WiFi网络的SSID和密码
const char* ssid = "666";
const char* password = "aa12345678";

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200); // 初始化串口，波特率115200
  Serial.println("connecting WiFi...");

  // 开始连接WiFi
  WiFi.begin(ssid, password);

  // 等待连接成功
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print("."); 
    Serial.println("");
  }
  Serial.println("WiFi connect success!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP()); // 打印ESP32的IP地址
}

void loop() {
  if (Serial.available() > 0) {
    String data = Serial.readString(); // 读取串口输入的数据
    data.trim(); // 去除字符串首尾的空格和换行符
    Serial.println(data); // 打印接收到的数据

    if (data == "led_on") {
      digitalWrite(LED_PIN, HIGH); 
    } 
    else if (data == "led_off") {
      digitalWrite(LED_PIN, LOW); 
    } 
  }
}