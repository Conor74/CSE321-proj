#include <Adafruit_BME280.h>

class Temperature
{
public:
    Adafruit_BME280 sensor;

    Temperature();

    bool begin();
    float getReading();
    float getHumidity();
};