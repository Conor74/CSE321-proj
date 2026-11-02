#include <Arduino.h>
#include <FreeRTOS.h>
#include <moisture.h>
Moisture::Moisture(int pin)
{
  sensorPin = pin;

  //change values after testing
  dryValue = 1;
  wetValue = 2;

  pinMode(sensorPin, INPUT);
  
}

int Moisture::getReading()
{
    // Read raw ADC value (0-4095 on ESP32-S3)
    return analogRead(sensorPin);
}

int Moisture::getPercentage()
{
  int reading = getReading();
  
  int percentage = (dryValue - reading) * 100 / (dryValue - wetValue);
  
  percentage = constrain(percentage, 0, 100);
  
  return percentage;
}
