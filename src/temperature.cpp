#include <Arduino.h>
#include <Wire.h>
#include <temperature.h>

Temperature::Temperature() {
}

bool Temperature::begin() {
    return sensor.begin(0x76);
}

float Temperature::getReading() {
    return sensor.readTemperature();
}

float Temperature::getHumidity() {
    return sensor.readHumidity();
}