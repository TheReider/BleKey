// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#include <BleKey.h>

BleKey keyboard;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("Starting ESP32 BleKey...");

    if (!keyboard.begin("ESP32 BleKey Test")) {
        Serial.println("BLE could not be started.");
        return;
    }

    keyboard.setBatteryLevel(100);
    Serial.println("BLE started as HID keyboard. Pair with \"ESP32 BleKey Test\".");
}

void loop() {
    static bool previousConnectionState = false;

    bool connected = keyboard.isConnected();

    if (connected != previousConnectionState) {
        previousConnectionState = connected;

        if (connected) {
            Serial.println("Device connected.");
        } else {
            Serial.println("Device disconnected. Advertising restarted.");
        }
    }

    delay(100);
}
