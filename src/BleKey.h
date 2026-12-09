// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#pragma once

#include <stdint.h>

#include "internal/Key.h"
#include "internal/KeyNames.h"
#include "internal/Keys.h"
#include "internal/MediaKeys.h"

class BleKey {
public:
    bool begin(const char* deviceName = "ESP32 BleKey");
    void end(bool releaseMemory = false); // releaseMemory = true frees RAM but BLE cant be started again until the ESP32 restarts

    bool isConnected() const;
    void setBatteryLevel(uint8_t percent);

    void setSecureConnections(bool enable); // LE Secure Connections pairing (default: on)

    void press(Key key);
    void release(Key key);
    void tap(Key key);

private:
    bool _active = false;
    uint8_t _battery = 100;
    bool _secureConnections = true;
};
