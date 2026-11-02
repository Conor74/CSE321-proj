#include <BH1750.h>

class Light
{
public:
    BH1750 sensor;

    Light();

    bool begin();
    float getReading();
};
