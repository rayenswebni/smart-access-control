//OLED messages

#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

class DisplayController {
public:
  DisplayController();

  bool begin();

  void showMessage(
    const char* line1,
    const char* line2,
    unsigned long holdMs = 0
  );

  void update(unsigned long now);

private:
  Adafruit_SSD1306 display;

  bool messageTimed = false;
  unsigned long messageStartedAt = 0;
  unsigned long messageDurationMs = 0;
};
