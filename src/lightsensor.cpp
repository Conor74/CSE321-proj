#include <Arduino.h>
#include <Wire.h>
#include <BH1750.h>
#include "light.h"

Light::Light()
{
}

bool Light::begin()
{
    return sensor.begin();
}

float Light::getReading()
{
    return sensor.readLightLevel();
}
