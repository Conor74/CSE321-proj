#include <Arduino.h>
#include <Wire.h>
#include <BH1750.h>
#include <light.h>
#include <tasks.h>

Light::Light()
{
}

bool Light::begin()
{
    return sensor.begin();
}

float Light::getReading()
{
    if(xSemaphoreTake(busMutex,portMAX_DELAY)){
       float temp = sensor.readLightLevel();
       xSemaphoreGive(busMutex);
       return temp;
    }
    else {
        return readings.lux;
    }
}
