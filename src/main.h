#ifndef MAIN_H
#define MAIN_H

#include <ESP32Servo.h>

void setup();
void loop();

void serialLog(const char *message);
void zeroServos();
void waveServo(Servo servo, int degIncrement, uint32_t msDelay);

#endif
