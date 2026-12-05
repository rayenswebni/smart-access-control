//System initialization and main loop

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

#include "config.h"

#include "src/hardware/rfid_reader.h"
#include "src/hardware/display.h"
#include "src/hardware/door.h"
#include "src/hardware/indicators.h"

#include "src/application/attendance.h"
#include "src/application/access_controller.h"




// ==========================================
// WIFI AND API CLIENT
// ==========================================
#include "src/network/wifi_manager.h"
#include "src/network/api_client.h"

ApiClient apiClient;
bool apiTestCompleted = false;

// ==========================================
// HARDWARE OBJECTS
// ==========================================

RFIDReader outsideReader(OUTSIDE_SS, OUTSIDE_RST);
RFIDReader insideReader(INSIDE_SS, INSIDE_RST);

DisplayController oledDisplay;
DoorController door;
IndicatorsController indicators;

WifiManagerController wifiManager;

// ==========================================
// APPLICATION OBJECTS
// ==========================================

AttendanceManager attendanceManager;

AccessController accessController(
  attendanceManager,
  oledDisplay,
  door,
  indicators
);

// ==========================================
// RFID SCAN COOLDOWN
// ==========================================

unsigned long outsideLastScanAt = 0;
unsigned long insideLastScanAt = 0;

// ==========================================
// RFID SCAN FUNCTION
// ==========================================

void scanReader(
  RFIDReader& reader,
  Direction direction,
  const char* location,
  unsigned long& lastScanAt
) {
  unsigned long now = millis();

  // Prevent repeated scans from the same reader
  if (
    lastScanAt != 0 &&
    now - lastScanAt < RFID_COOLDOWN_MS
  ) {
    return;
  }

  String uid;

  // Check whether a card was detected
  if (!reader.readCardUID(uid)) {
    return;
  }

  // Record scan time
  lastScanAt = now;

  Serial.println();
  Serial.println("--------------------------");

  Serial.print("Reader: ");
  Serial.println(location);

  // Send card information to the access controller
  accessController.processCard(uid, direction);

  Serial.println("--------------------------");
}


// ==========================================
// API TEST FUNCTION
// ==========================================


void testApiConnection() {
  if (!wifiManager.isConnected()) {
    Serial.println("API test skipped: Wi-Fi disconnected");
    return;
  }

  String payload = R"({
    "deviceId": "terminal-001",
    "readerId": "outside-reader",
    "credentialType": "RFID",
    "credential": "01:02:03:04",
    "direction": "ENTRY",
    "requestId": "test-request-001"
  })";

  int httpCode;
  String response;
  String error;

  bool success = apiClient.postJson(
    "https://httpbin.org/post",
    payload,
    httpCode,
    response,
    error
  );

  Serial.println();
  Serial.println("========== API TEST ==========");

  if (success && httpCode == 200) {
    Serial.println("API TEST SUCCESSFUL");
    Serial.println("The server received our JSON request.");
  } else {
    Serial.println("API TEST FAILED");
    Serial.println(error);
  }

  Serial.println("==============================");
}






// ==========================================
// SETUP
// ==========================================

void setup() {
  Serial.begin(115200);

  Serial.println();
  Serial.println("==========================");
  Serial.println(" SMART ACCESS CONTROL");
  Serial.println("==========================");

  // Initialize SPI communication
  SPI.begin(
    SPI_SCK,
    SPI_MISO,
    SPI_MOSI
  );

  // Initialize RFID readers
  outsideReader.begin();
  insideReader.begin();

  Serial.println("RFID readers initialized");

  // Initialize I2C communication
  Wire.begin(OLED_SDA, OLED_SCL);

  // Initialize OLED display
  if (!oledDisplay.begin()) {
    Serial.println("OLED initialization failed!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("OLED initialized");

  // Initialize door servo
  door.begin();

  // Initialize LEDs and buzzer
  indicators.begin();

  // Startup message
  oledDisplay.showMessage(
    "System Ready",
    "Scan your card",
    STARTUP_MESSAGE_MS
  );

  wifiManager.begin("Wokwi-GUEST", "", 6);

  Serial.println();
  Serial.println("System initialization complete");
  Serial.println("Waiting for RFID cards...");
  Serial.println("==========================");
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {
  unsigned long now = millis();

  //WIFI Manager
  wifiManager.update();

  // Update hardware timers
  door.update(now);
  indicators.update(now);
  oledDisplay.update(now);

  // Outside reader = ENTRY
  scanReader(
    outsideReader,
    ENTRY,
    "OUTSIDE",
    outsideLastScanAt
  );

  // Inside reader = EXIT
  scanReader(
    insideReader,
    EXIT,
    "INSIDE",
    insideLastScanAt
  );

  if (!apiTestCompleted && wifiManager.isConnected()) {
    apiTestCompleted = true;
    testApiConnection();
  }

}

