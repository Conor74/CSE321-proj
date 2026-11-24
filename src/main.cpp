#include <Arduino.h>
#include <Wire.h>
#include <FreeRTOS.h>
#include <sonic.h>
#include <moisture.h>
#include <light.h>
#include <temperature.h>

const int light_pin = 1;
const int pump_pin = 2;

const int trig_pin = 39;
const int echo_pin = 38;

const int lcd_sda = 6;
const int lcd_scl = 7;

const int moisture_pin = 8;

const int light_sensor_sda = 12;
const int light_sensor_scl = 13;

const int temp_sensor_sda = 12;
const int temp_sensor_scl = 13;

Sonic water(trig_pin, echo_pin);
Moisture soil(moisture_pin);
Light lightSensor;
Temperature tempSensor;

void setup() {
  Serial.begin(9600);
  pinMode(water.trigPin, OUTPUT);
  pinMode(water.echoPin, INPUT);
  pinMode(pump_pin, OUTPUT);
  pinMode(light_pin,OUTPUT);
  pinMode(moisture_pin, INPUT);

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
}

void loop() {
  // Test light & pump
  /*
  digitalWrite(pump_pin,HIGH);
  digitalWrite(light_pin,HIGH);
  delay(1000);
  digitalWrite(light_pin,LOW);
  delay(1000);
  */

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
  /*
  Serial.print("Temperature: ");
  Serial.print(tempSensor.getReading());
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(tempSensor.getHumidity());
  Serial.println(" %");
  delay(1000);
  */
}