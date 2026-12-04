
#include "indicators.h"
#include "../../config.h"

void IndicatorsController::begin() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  clear();

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Indicators initialized");
}

void IndicatorsController::clear() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  active = false;
  startedAt = 0;
  durationMs = 0;
}

void IndicatorsController::showGranted(
  unsigned long durationMs
) {
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  active = true;
  startedAt = millis();
  this->durationMs = durationMs;

  beepGranted();
}

void IndicatorsController::showDenied(
  unsigned long durationMs
) {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  active = true;
  startedAt = millis();
  this->durationMs = durationMs;

  beepDenied();
}

void IndicatorsController::beepGranted() {
  tone(BUZZER_PIN, 2000, 150);
}

void IndicatorsController::beepDenied() {
  tone(BUZZER_PIN, 500, 500);
}

void IndicatorsController::update(unsigned long now) {
  if (
    active &&
    now - startedAt >= durationMs
  ) {
    clear();
  }
}
