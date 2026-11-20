#ifndef CLOUDCONTROL_H
#define CLOUDCONTROL_H

#include <Arduino.h>

extern volatile bool need_send_buzzer_cmd;
extern volatile bool buzzer_state;

void Cloud_Callback(char* topic, byte* payload, unsigned int length);

#endif