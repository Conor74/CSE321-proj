//Sensor Pins
const int light_pin = 1;
const int pump_pin = 2;

const int trig_pin = 9;
const int echo_pin = 10;

const int lcd_sda = 6;
const int lcd_scl = 7;

const int moisture_pin = 8;

const int light_sensor_sda = 12;
const int light_sensor_scl = 13;

const int temp_sensor_sda = 12;
const int temp_sensor_scl = 13;

// Sensor Thresholds (TODO: TEST)
const int moisture_threshold = 30; // minimum moisture to water, percentage
const int light_threshold = 200; // minimum birghtness to turn on light, lux
const int water_distance_threshold = 20; // minimum threshold for water, distance cm

// Timing (ms) (TODO: TEST)
const int pump_duration = 2000;
const int pump_cooldown = 60000;
const int sensor_interval = 2000;
const int light_duration = 10000;
const int light_cooldown = 5000;
const int display_time = 15000;
