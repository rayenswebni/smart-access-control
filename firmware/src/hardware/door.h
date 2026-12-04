//Servo lock/unlock


#pragma once

#include <Arduino.h>
#include <ESP32Servo.h>

class DoorController {
public:
  DoorController();

  void begin();
  void unlock();
  void lock();
  void update(unsigned long now);

  bool isUnlocked() const;

private:
  Servo servo;

  bool unlocked = false;
  unsigned long unlockStartedAt = 0;
};
