#include <Arduino.h>
#include <Wire.h>
#include <FreeRTOS.h>
#include <sonic.h>
#include <moisture.h>
#include <light.h>
#include <temperature.h>
#include <config.h>
#include <display.h>
#include <tasks.h>

Sonic water(trig_pin, echo_pin);
Moisture soil(moisture_pin);
Light lightSensor;
Temperature tempSensor;

QueueHandle_t sensorQueue;
SemaphoreHandle_t busMutex=xSemaphoreCreateMutex();

void setup() {
  Serial.begin(9600);
  pinMode(water.trigPin, OUTPUT);
  pinMode(water.echoPin, INPUT);
  pinMode(pump_pin, OUTPUT);
  pinMode(light_pin,OUTPUT);
  pinMode(moisture_pin, INPUT);

  Wire1.begin(lcd_sda, lcd_scl);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  Wire.begin(light_sensor_sda, light_sensor_scl); //same as temp sensor
  if(lightSensor.begin()) {
    Serial.println("Light sensor good");
  } else {
    Serial.println("Light sensor no bueno");
  }
  if(tempSensor.begin()) {
    Serial.println("Temp sensor good");
  } else {
    Serial.println("Temp sensor no bueno");
  }
  Serial.print("Setup done");
  

  xTaskCreate(vSensorTask, "SensorTask", 4096, NULL, 2, NULL);
  sensorQueue = xQueueCreate(1, sizeof(SensorData));
  if (sensorQueue == NULL)
  {
    Serial.println("Queue creation failed");
    return;
  }
  
  xTaskCreate(vControlTask, "ControlTask", 4096, NULL, 3, NULL);

  xTaskCreate(vDisplayTask, "DisplayTask", 4096, NULL, 1, NULL);

}

void loop() {
  /*

  // Test light & pump
  digitalWrite(pump_pin,HIGH);
  digitalWrite(light_pin,HIGH);
  delay(1000);
  digitalWrite(light_pin,LOW);
  delay(1000);

  // Test Ultrasonic sensor
  long distance = water.getReading();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Test soil moisture
  Serial.print("Moisture: ");
  Serial.println(soil.getReading());
  delay(1000);

  // test light
  
  float lux = lightSensor.getReading();
  Serial.print("Light: ");
  Serial.print(lux);
  Serial.println(" lux");
  

  // Test temperature/humdity sensor
  
  Serial.print("Temperature: ");
  Serial.print(tempSensor.getReading());
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(tempSensor.getHumidity());
  Serial.println(" %");
  delay(1000);

  */
}