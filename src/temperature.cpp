#include <Arduino.h>
#include <Wire.h>
#include <temperature.h>
#include <tasks.h>
Temperature::Temperature() {
}

bool Temperature::begin() {
    return sensor.begin(0x76);
}

float Temperature::getReading() {
    if(xSemaphoreTake(busMutex, portMAX_DELAY)==pdTRUE){
        float temp = sensor.readTemperature();
        xSemaphoreGive(busMutex);
        return temp;
    }
    else{
        return readings.temperature;
    }
}

float Temperature::getHumidity() {
     if(xSemaphoreTake(busMutex, portMAX_DELAY)==pdTRUE){
        float temp = sensor.readHumidity();
        xSemaphoreGive(busMutex);
        return temp;
    }
    else{
        return readings.humidity;
    }
}