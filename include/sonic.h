class Sonic
{
public:
    int trigPin;
    int echoPin;
    long duration;
    long cm;

    Sonic(int trig, int echo);

    long getReading();
};