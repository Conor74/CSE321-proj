
class Moisture
{
public:
    int sensorPin;
    int dryValue;
    long wetValue;

    Moisture(int pin);

    int getReading();
    int getPercentage();
};
