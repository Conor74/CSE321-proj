#include <Arduino.h>
#include <FreeRTOS.h>
#include<sonic.h>
#include <moisture.h>
#include <lightsensor.h>

void vTempTask(void *pvParameters){
//task that would turn light on or pump water

vTaskDelete(NULL);
}

void vTrigger(void *pvParameters){
    //triggers said tasks
    //would make a super large priority to give them all
    xTaskCreate(vTempTask,"TempTask", 2048, NULL, 10, NULL);
}

