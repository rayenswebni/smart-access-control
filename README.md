# Smart Access Control

ESP32-S3 firmware for a two-way RFID access control and attendance system. An outside reader records entry and an inside reader records exit. Known cards unlock the servo-controlled door and show the employee's name on the OLED; unknown cards or invalid attendance transitions are denied.

## Hardware

- ESP32-S3 DevKit
- Two MFRC522 RFID readers
- SSD1306 OLED display
- Servo, red and green LEDs, and buzzer

The pin assignments are in [`firmware/config.h`](firmware/config.h), and the Wokwi circuit is defined in [`firmware/diagram.json`](firmware/diagram.json).

## Build

Open `firmware/firmware.ino` in the Arduino IDE, select an ESP32-S3 board, and install the libraries listed in [`firmware/libraries.txt`](firmware/libraries.txt). The firmware connects to the `Wokwi-GUEST` Wi-Fi network at startup.

With Arduino CLI, install the ESP32 core and listed libraries, then compile:

```sh
arduino-cli core install esp32:esp32
arduino-cli lib install MFRC522 Keypad "Adafruit SSD1306" "Adafruit GFX Library" ESP32Servo
arduino-cli compile --fqbn esp32:esp32:esp32s3 firmware
```

Wokwi uses the compiled firmware and ELF paths configured in [`firmware/wokwi.toml`](firmware/wokwi.toml). Build outputs are generated under `firmware/build/` and are excluded from Git.
