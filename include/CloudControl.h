#ifndef CLOUDCONTROL_H
#define CLOUDCONTROL_H

#include <Arduino.h>

void Cloud_Callback(char* topic, byte* payload, unsigned int length);

#endif