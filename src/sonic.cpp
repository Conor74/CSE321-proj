#include <Arduino.h>
#include <FreeRTOS.h>
#include <sonic.h>
Sonic::Sonic(int trigP, int echoP)
{
    trigPin = trigP;
    echoPin = echoP;
}

long Sonic::getReading()
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH, 30000);

    cm = (duration / 2) / 29.1;   // Divide by 29.1 or multiply by 0.0343

    return cm;
}