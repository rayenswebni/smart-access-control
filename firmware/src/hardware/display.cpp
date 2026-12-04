
#include "display.h"
#include "../../config.h"

DisplayController::DisplayController()
  : display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1) {
}

bool DisplayController::begin() {
  return display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDR
  );
}

void DisplayController::showMessage(
  const char* line1,
  const char* line2,
  unsigned long holdMs
) {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 15);
  display.println(line1);

  display.setCursor(0, 35);
  display.println(line2);

  display.display();

  messageTimed = (holdMs > 0);
  messageStartedAt = millis();
  messageDurationMs = holdMs;
}

void DisplayController::update(unsigned long now) {
  if (
    messageTimed &&
    now - messageStartedAt >= messageDurationMs
  ) {
    messageTimed = false;

    showMessage("Scan your card", "Waiting...");
  }
}
