
#include "door.h"
#include "../../config.h"

DoorController::DoorController() {
}

void DoorController::begin() {
  servo.setPeriodHertz(50);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(0);

  unlocked = false;
  unlockStartedAt = 0;

  Serial.println("Door controller initialized");
}

void DoorController::unlock() {
  if (!unlocked) {
    servo.write(90);
    unlocked = true;

    Serial.println("DOOR: UNLOCKED");
  }

  // Extend unlock period on another valid scan
  unlockStartedAt = millis();
}

void DoorController::lock() {
  if (!unlocked) {
    return;
  }

  servo.write(0);
  unlocked = false;
  unlockStartedAt = 0;

  Serial.println("DOOR: LOCKED");
}

void DoorController::update(unsigned long now) {
  if (
    unlocked &&
    now - unlockStartedAt >= DOOR_UNLOCK_MS
  ) {
    lock();
  }
}

bool DoorController::isUnlocked() const {
  return unlocked;
}
