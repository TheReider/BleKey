// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#include <BleKey.h>

BleKey keyboard;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("Starting ESP32 BleKey...");

    if (!keyboard.begin("ESP32 BleKey Volume")) {
        Serial.println("BLE could not be started.");
        return;
    }

    keyboard.setBatteryLevel(100);
    Serial.println("BLE started as HID keyboard. Pair with \"ESP32 BleKey Volume\".");
}

void loop() {
    if (keyboard.isConnected()) {
        // Toggle mute/unmute
        keyboard.tap(KEY_MEDIA_MUTE);
        delay(2000);
        keyboard.tap(KEY_MEDIA_MUTE);
        delay(2000);
        
        // Press volume up; release
        keyboard.press(KEY_MEDIA_VOLUME_UP);
        delay(2000);
        keyboard.release(KEY_MEDIA_VOLUME_UP);

        delay(1000);

        // Press volume down; release
        keyboard.press(KEY_MEDIA_VOLUME_DOWN);
        delay(2000);
        keyboard.release(KEY_MEDIA_VOLUME_DOWN);

        delay(5000);
    }
}
