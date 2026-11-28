#include <Arduino.h>
#include <FreeRTOS.h>
#include <tasks.h>
#include <config.h>
#include <sonic.h>
#include <moisture.h>
#include <light.h>
#include <temperature.h>

extern Sonic water;
extern Moisture soil;
extern Light lightSensor;
extern Temperature tempSensor;

void vSensorTask(void *pvParameters)
{
    SensorData readings;

    while (1)
    {
        readings.distance = water.getReading();
        readings.moisture = soil.getReading();
        readings.lux = lightSensor.getReading();
        readings.temperature = tempSensor.getReading();
        readings.humidity = tempSensor.getHumidity();

        Serial.println("---Sensor Task Print---");
        
        // Ultrasonic sensor
        Serial.print("Distance: ");
        Serial.print(readings.distance);
        Serial.println(" cm");

        // Soil moisture sensor
        Serial.print("Moisture: ");
        Serial.println(readings.moisture);

        // Light sensor
        Serial.print("Light: ");
        Serial.print(readings.lux);
        Serial.println(" lux");

        // Temperature sensor
        Serial.print("Temperature: ");
        Serial.print(readings.temperature);
        Serial.println(" C");

        // Humidity
        Serial.print("Humidity: ");
        Serial.print(readings.humidity);
        Serial.println(" %");

        Serial.println("----------------");

        xQueueOverwrite(sensorQueue, &readings);

        Serial.println("Sensor data sent to queue");
        
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vControlTask(void *pvParameters)
{
    SensorData readings;

    while (1)
    {
        if (xQueueReceive(sensorQueue, &readings, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("---Control Task---");

            Serial.print("Distance: ");
            Serial.println(readings.distance);

            Serial.print("Moisture: ");
            Serial.println(readings.moisture);

            Serial.print("Light: ");
            Serial.println(readings.lux);

            Serial.print("Temperature: ");
            Serial.println(readings.temperature);

            Serial.print("Humidity: ");
            Serial.println(readings.humidity);
        }
    }
}