
#include "wifi_manager.h"

void WifiManagerController::begin(
  const char* ssid,
  const char* password,
  int channel
) {
  networkSSID = ssid;
  networkPassword = password;
  networkChannel = channel;

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);

  Serial.println();
  Serial.println("Initializing Wi-Fi...");

  connect();
}

void WifiManagerController::connect() {
  Serial.print("Connecting to: ");
  Serial.println(networkSSID);

  WiFi.begin(
    networkSSID.c_str(),
    networkPassword.c_str(),
    networkChannel
  );

  lastAttemptAt = millis();
}

void WifiManagerController::update() {
  if (WiFi.status() == WL_CONNECTED) {
    if (!connectionMessagePrinted) {
      Serial.println();
      Serial.println("Wi-Fi connected!");
      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());

      connectionMessagePrinted = true;
    }

    return;
  }

  if (connectionMessagePrinted) {
    Serial.println("Wi-Fi connection lost!");
    connectionMessagePrinted = false;
  }

  unsigned long now = millis();

  if (now - lastAttemptAt >= RECONNECT_INTERVAL_MS) {
    Serial.println("Retrying Wi-Fi connection...");
    connect();
  }
}

bool WifiManagerController::isConnected() const {
  return WiFi.status() == WL_CONNECTED;
}
