#include <FreeRTOS.h>
#include <FreeRTOS/queue.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

struct SensorData {
    long distance;
    int moisture;
    float lux;
    float temperature;
    float humidity;
};

extern QueueHandle_t sensorQueue;
extern SemaphoreHandle_t busMutex;
extern SensorData readings;
extern Adafruit_SSD1306 display;

void vSensorTask(void *pvParameters);
void vControlTask(void *pvParameters);
void vPumpTask(void *pvParameters);
void vLightTask(void *pvParameters);
void vDisplayTask(void *pvParameters);
void vFillMessageTask(void *pvParamaters);