#include <Arduino.h>
#include <FreeRTOS.h>
#include<sonic.h>
#include <moisture.h>
#include <lightsensor.h>

Sonic water(47,48);
void setup() {
  Serial.begin(115200);
  pinMode(water.trigPin, OUTPUT);
  pinMode(water.echoPin, INPUT);
  // put your setup code here, to run once:
}

void loop() {
  Serial.println(water.getReading());
  Serial.print("cm");
  // put your main code here, to run repeatedly:
}
