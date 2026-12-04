#pragma once

#include <Arduino.h>
#include <WiFi.h>

class WifiManagerController {
public:
  void begin(
    const char* ssid,
    const char* password,
    int channel = 6
  );

  void update();
  bool isConnected() const;

private:
  String networkSSID;
  String networkPassword;

  int networkChannel = 6;

  unsigned long lastAttemptAt = 0;
  static constexpr unsigned long RECONNECT_INTERVAL_MS = 5000;

  bool connectionMessagePrinted = false;

  void connect();
};
