#include <Arduino.h>
#include <FreeRTOS.h>
#include <tasks.h>
#include <config.h>
#include <sonic.h>
#include <moisture.h>
#include <light.h>
#include <temperature.h>
#include <math.h>
#include <display.h>

extern Sonic water;
extern Moisture soil;
extern Light lightSensor;
extern Temperature tempSensor;

TaskHandle_t pumpTaskHandle = NULL;
TickType_t lastWatering = 0;
bool hasWatered = false;
volatile bool blocklow = false;

TaskHandle_t lightTaskHandle = NULL;
TickType_t lastLighting = 0;
bool hasLighted = false;
SensorData readings;
TaskHandle_t displayHandle = NULL;

void vSensorTask(void *pvParameters)
{

    while (1)
    {
        readings.distance = water.getReading();
        readings.moisture = soil.getReading(); // TODO: CHANGE TO getPercentage once sensor is confirmed to work & callibrated
        readings.lux = lightSensor.getReading();
        readings.temperature = tempSensor.getReading();
        readings.humidity = tempSensor.getHumidity();

        /*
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
        */

        xQueueOverwrite(sensorQueue, &readings);

        Serial.println("Sensor data sent to queue");
        
        vTaskDelay(pdMS_TO_TICKS(sensor_interval));
    }
}

void vControlTask(void *pvParameters)
{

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

            Serial.println("----------------");



            if(pumpTaskHandle != NULL && eTaskGetState(pumpTaskHandle) == eSuspended) { // check for completed task, if so delete it
                vTaskDelete(pumpTaskHandle);
                pumpTaskHandle = NULL;
                lastWatering = xTaskGetTickCount();

            }
            if (readings.distance <= 0) {
                Serial.println("Reservior sensor error");
            }
            else if (readings.distance >= water_distance_threshold) {
                Serial.println("Need to fill reservoir");
                if(displayHandle==NULL){
                    blocklow=true;
                    xTaskCreate(vFillMessageTask, "FillMessageTask", 4096, NULL, 4, &displayHandle);
                }
            }
            else {
                Serial.println("Resevior good");
                if(displayHandle!=NULL){
                    vTaskDelete(displayHandle);
                    displayHandle=NULL;
                    blocklow=false;
                }

            }
            if(readings.moisture >= 0 && readings.moisture < moisture_threshold 
            && readings.distance > 0 && readings.distance < water_distance_threshold) { // if meets all conditions: Moisture Below Threshold AND Water Resevior filled
                if (pumpTaskHandle == NULL) {
                    if (!hasWatered || xTaskGetTickCount() - lastWatering >= pdMS_TO_TICKS(pump_cooldown)) { // And its been long enough since the last watering, or it hasn't been watered yet
                        if(xTaskCreate(vPumpTask, "PumpTask", 4096, NULL, 4, &pumpTaskHandle) == pdPASS) { // create the pump task
                            Serial.println("Watering needed");
                            hasWatered = true;
                        }
                    }
                }
            }

            if (lightTaskHandle != NULL && eTaskGetState(lightTaskHandle) == eSuspended)
            {
                vTaskDelete(lightTaskHandle);
                lightTaskHandle = NULL;
                lastLighting = xTaskGetTickCount();
            }

            if (readings.lux < 0 || !isfinite(readings.lux)) {
                Serial.println("Light sensor error");
            }
            else if (readings.lux < light_threshold) {
                if(!hasLighted || xTaskGetTickCount() - lastLighting >= pdMS_TO_TICKS(light_cooldown)) {
                    if(lightTaskHandle == NULL) {
                        if(xTaskCreate(vLightTask, "LightTask", 4096, NULL, 4, &lightTaskHandle) == pdPASS) {
                            Serial.println("Grow Light Needed");
                            hasLighted = true;
                        }
                    }
                }
            }
            else {
                Serial.println("Light Level Good");
            }
        }
    }
}


void vPumpTask(void *pvParameters)
{
    Serial.println("Pump ON");
    // digitalWrite(pump_pin, HIGH); TODO: Enable once water % is calibrated

    vTaskDelay(pdMS_TO_TICKS(pump_duration));

    // digitalWrite(pump_pin, LOW); TODO: Enable once water % is calibrated
    Serial.println("Pump OFF");

    vTaskSuspend(NULL);
}

void vLightTask(void *pvParameters)
{
    Serial.println("Grow Light ON");
    digitalWrite(light_pin, HIGH);

    vTaskDelay(pdMS_TO_TICKS(light_duration));

    digitalWrite(light_pin, LOW);
    Serial.println("Grow Light OFF");

    vTaskSuspend(NULL);
}

void vDisplayTask(void *pvParameters){
int buf = sizeof(SensorData);
char words[buf+256];
while(1){
    if(blocklow==false){
        snprintf(words,sizeof(words),
        "Temp:%.1f Moist:%d Lux:%.0f Depth:%.1f", 
        readings.temperature,     
        readings.moisture,
        readings.lux,
        readings.distance);
        produceScrollText(words);
    }
    vTaskDelay(pdMS_TO_TICKS(display_time));
    }
}

void vFillMessageTask(void *pvParamaters){
    int buf = 64;
    char words[buf];
    while(1){
        snprintf(words,sizeof(words),"Fill Reservior");
        produceScrollText(words);
        vTaskDelay(pdMS_TO_TICKS(display_time));
    }
}