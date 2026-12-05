
#include "api_client.h"

#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WiFi.h>

bool ApiClient::postJson(
  const String& url,
  const String& jsonPayload,
  int& httpCode,
  String& responseBody,
  String& errorMessage
) {
  httpCode = -1;
  responseBody = "";
  errorMessage = "";

  // Check Wi-Fi connection first
  if (WiFi.status() != WL_CONNECTED) {
    errorMessage = "Wi-Fi is not connected";
    return false;
  }

  WiFiClientSecure secureClient;

  // Prototype only: skip certificate validation.
  // Replace this with proper certificate validation
  // before using this system in production.
  secureClient.setInsecure();

  HTTPClient http;

  http.setConnectTimeout(5000);
  http.setTimeout(5000);

  Serial.println();
  Serial.println("Sending HTTP POST request...");
  Serial.print("URL: ");
  Serial.println(url);

  if (!http.begin(secureClient, url)) {
    errorMessage = "HTTP initialization failed";
    return false;
  }

  http.addHeader("Content-Type", "application/json");
  http.addHeader("Accept", "application/json");

  httpCode = http.POST(jsonPayload);

  if (httpCode > 0) {
    responseBody = http.getString();

    Serial.print("HTTP status: ");
    Serial.println(httpCode);

    Serial.println("Server response:");
    Serial.println(responseBody);
  } else {
    errorMessage = HTTPClient::errorToString(httpCode);

    Serial.print("HTTP request failed: ");
    Serial.println(errorMessage);
  }

  http.end();

  // True means an HTTP response was received.
  // It does not necessarily mean the server accepted the request.
  return httpCode > 0;
}
