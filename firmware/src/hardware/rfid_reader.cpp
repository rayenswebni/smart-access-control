
#include "rfid_reader.h"

RFIDReader::RFIDReader(byte ssPin, byte rstPin)
  : reader(ssPin, rstPin) {
}

void RFIDReader::begin() {
  reader.PCD_Init();
}

bool RFIDReader::readCardUID(String& uid) {

  if (!reader.PICC_IsNewCardPresent()) {
    return false;
  }

  if (!reader.PICC_ReadCardSerial()) {
    return false;
  }

  uid = "";

  for (byte i = 0; i < reader.uid.size; i++) {

    if (reader.uid.uidByte[i] < 0x10) {
      uid += "0";
    }

    uid += String(
      reader.uid.uidByte[i],
      HEX
    );

    if (i < reader.uid.size - 1) {
      uid += ":";
    }
  }

  uid.toUpperCase();

  // Finish communication with the card
  reader.PICC_HaltA();
  reader.PCD_StopCrypto1();

  return true;
}
