// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#pragma once

#include <stdint.h>

class BleKey {
public:
    bool begin(const char* deviceName = "ESP32 BleKey");
    void end();

    bool isConnected() const;
    void setBatteryLevel(uint8_t percent);

private:
    void createBatteryService();
    void startAdvertising();

    bool _active = false;
    uint8_t _battery = 100;
};
