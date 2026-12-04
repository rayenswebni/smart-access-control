//LEDs and buzzer

#pragma once

#include <Arduino.h>

class IndicatorsController {
public:
  void begin();

  void showGranted(
    unsigned long durationMs
  );

  void showDenied(
    unsigned long durationMs
  );

  void beepGranted();
  void beepDenied();

  void update(unsigned long now);

private:
  void clear();

  bool active = false;
  unsigned long startedAt = 0;
  unsigned long durationMs = 0;
};
