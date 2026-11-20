#ifndef MQTTCONNECT_H
#define MQTTCONNECT_H

#include <Arduino.h>

void MQTT_Init();
void MQTT_Loop();
void MQTT_SendAttributes(const char* json);

#endif