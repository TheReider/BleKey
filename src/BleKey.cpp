// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#include "BleKey.h"

#include "internal/Profile.h"

#include <Arduino.h>
#include <esp_arduino_version.h>

#if ESP_ARDUINO_VERSION_MAJOR < 4
#error "ESP32 BleKey 0.2+ requires Arduino-ESP32 core 4.x. For core 3.x install ESP32 BleKey 0.1.0."
#endif

#include <BLE.h>

namespace {

    BLEServer         server;
    BLEHIDDevice*     hid = nullptr;
    BLECharacteristic hidReportChar;
    BLECharacteristic hidMediaReportChar;

    void setupSecurity(bool secureConnections) {
        BLESecurity security = BLE.getSecurity();
        security.setAuthenticationMode(true, false, secureConnections); // bonding, no MITM (no display/keypad)
    }

    void setupHid() {
        hid = new BLEHIDDevice(server);
        hid->manufacturer("ESP32 BleKey");
        hid->pnp(profile::PNP_VENDOR_ID_SOURCE, profile::PNP_VENDOR_ID, profile::PNP_PRODUCT_ID, profile::PNP_VERSION);
        hid->hidInfo(0x00, 0x01);
        hid->reportMap(profile::kReportMap, static_cast<uint16_t>(profile::kReportMapSize));
        hidReportChar      = hid->inputReport(profile::REPORT_ID_KEYBOARD);
        hidMediaReportChar = hid->inputReport(profile::REPORT_ID_MEDIA);
    }

    void setupAdvertising() {
        BLEAdvertising advertising = BLE.getAdvertising();
        advertising.setAppearance(profile::APPEARANCE_HID_KEYBOARD);
        advertising.addServiceUUID(hid->hidService().getUUID());
        advertising.setScanResponse(true);
    }

    void teardown(bool releaseMemory) {
        BLE.end(releaseMemory);
        delete hid;
        hid                = nullptr;
        server             = BLEServer();
        hidReportChar      = BLECharacteristic();
        hidMediaReportChar = BLECharacteristic();
    }

} // namespace

bool BleKey::begin(const char* deviceName) {
    if (_active) {
        return true;
    }

    if (!BLE.begin(deviceName)) {
        return false;
    }

    setupSecurity(_secureConnections);
    server = BLE.createServer();
    server.advertiseOnDisconnect(true);
    setupHid();

    if (!server.start()) {
        teardown(false);
        return false;
    }
    hid->setBatteryLevel(_battery);

    setupAdvertising();
    if (!BLE.getAdvertising().start()) {
        teardown(false);
        return false;
    }

    _active = true;
    return true;
}

void BleKey::end(bool releaseMemory) {
    if (!_active) {
        return;
    }

    teardown(releaseMemory);
    _active = false;
}

void BleKey::press(Key key) {
    if (!isConnected()) {
        return;
    }

    if (key.isMedia()) {
        const uint16_t usage = key.code();
        uint8_t down[] = {static_cast<uint8_t>(usage), static_cast<uint8_t>(usage >> 8)};
        hidMediaReportChar.setValue(down, sizeof(down));
        hidMediaReportChar.notify();
        return;
    }

    const uint8_t usage = static_cast<uint8_t>(key.code());
    uint8_t report[8]   = {};
    if (usage >= 0xE0 && usage <= 0xE7) {
        report[0] = static_cast<uint8_t>(1u << (usage - 0xE0));
    } else if (usage != 0) {
        report[2] = usage;
    } else {
        return;
    }

    hidReportChar.setValue(report, sizeof(report));
    hidReportChar.notify();
}

void BleKey::release(Key key) {
    if (!isConnected()) {
        return;
    }

    if (key.isMedia()) {
        uint8_t up[] = {0, 0};
        hidMediaReportChar.setValue(up, sizeof(up));
        hidMediaReportChar.notify();
        return;
    }

    uint8_t empty[8] = {};
    hidReportChar.setValue(empty, sizeof(empty));
    hidReportChar.notify();
}

void BleKey::tap(Key key) {
    press(key);
    delay(10);
    release(key);
}

bool BleKey::isConnected() const {
    return _active && server.getConnectedCount() > 0;
}

void BleKey::setBatteryLevel(uint8_t percent) {
    if (percent > 100) {
        percent = 100;
    }
    _battery = percent;

    if (hid != nullptr) {
        hid->setBatteryLevel(_battery);
    }
}

void BleKey::setSecureConnections(bool enable) {
    _secureConnections = enable;
}
