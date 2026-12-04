//RFID initialization and UID reading

#pragma once

#include <Arduino.h>
#include <MFRC522.h>

class RFIDReader {
public:
  RFIDReader(byte ssPin, byte rstPin);

  void begin();

  bool readCardUID(String& uid);

private:
  MFRC522 reader;
};
