#pragma once

#include <Arduino.h>

class ApiClient {
public:
  bool postJson(
    const String& url,
    const String& jsonPayload,
    int& httpCode,
    String& responseBody,
    String& errorMessage
  );
};
