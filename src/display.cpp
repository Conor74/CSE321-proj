#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
int oledW = 128;
int oledH = 32; 

Adafruit_SSD1306 display(oledW, oledH, &Wire, -1);
void produceScrollText(char* say) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 0);
  display.println(F(say));
  display.display();
  vTaskDelay(pdMS_TO_TICKS(10));
}