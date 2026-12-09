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
    void end();

    bool isConnected() const;
    void setBatteryLevel(uint8_t percent);

    // LE Secure Connections pairing (default: on)
    void setSecureConnections(bool enable);

    void press(Key key);
    void release(Key key);
    void tap(Key key);

private:
    bool _active = false;
    uint8_t _battery = 100;
    bool _secureConnections = true;
};
