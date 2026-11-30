#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <task.h>
int oledW = 128;
int oledH = 32; 

Adafruit_SSD1306 display(oledW, oledH, &Wire1, -1);
void produceScrollText(char* say) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 0);
  display.println(F(say));
  display.display();
}