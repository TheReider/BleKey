// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#include "BleKey.h"

#include "internal/Profile.h"

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEHIDDevice.h>
#include <BLEServer.h>
#include <BLESecurity.h>

namespace {

    BLEServer*         server             = nullptr;
    BLEHIDDevice*      hid                = nullptr;
    BLECharacteristic* hidReportChar      = nullptr;
    BLECharacteristic* hidMediaReportChar = nullptr;
    bool               connected          = false;

    class ServerCallbacks : public BLEServerCallbacks {
        void onConnect(BLEServer*) override {
            connected = true;
        }

        void onDisconnect(BLEServer* pServer) override {
            connected = false;
            pServer->startAdvertising();
        }
    };

    void createHid() {
        hid = new BLEHIDDevice(server);
        hidReportChar = hid->inputReport(profile::REPORT_ID_KEYBOARD);
        hidMediaReportChar = hid->inputReport(profile::REPORT_ID_MEDIA);

        hid->manufacturer()->setValue("ESP32 BleKey");
        hid->pnp(profile::PNP_VENDOR_ID_SOURCE, profile::PNP_VENDOR_ID, profile::PNP_PRODUCT_ID, profile::PNP_VERSION);
        hid->hidInfo(0x00, 0x01);
    }

    void enableBonding() {
        BLESecurity* security = new BLESecurity();
        security->setAuthenticationMode(ESP_LE_AUTH_BOND);
    }

    void startHid(uint8_t battery) {
        hid->reportMap(const_cast<uint8_t*>(profile::kReportMap), static_cast<uint16_t>(profile::kReportMapSize));
        hid->startServices();
        hid->setBatteryLevel(battery);
    }

    void startAdvertising() {
        BLEAdvertising* advertising = BLEDevice::getAdvertising();
        advertising->setAppearance(profile::APPEARANCE_HID_KEYBOARD);
        advertising->addServiceUUID(hid->hidService()->getUUID());
        advertising->setScanResponse(true);
        advertising->start();
    }

} // namespace

bool BleKey::begin(const char* deviceName) {
    if (_active) {
        return true;
    }

    BLEDevice::init(deviceName);
    server = BLEDevice::createServer();
    server->setCallbacks(new ServerCallbacks());

    createHid();
    enableBonding();
    startHid(_battery);
    startAdvertising();

    _active = true;
    return true;
}

void BleKey::end() {
    if (!_active) {
        return;
    }

    BLEDevice::deinit(true);
    server             = nullptr;
    hid                = nullptr;
    hidReportChar      = nullptr;
    hidMediaReportChar = nullptr;
    connected          = false;
    _active            = false;
}

void BleKey::press(Key key) {
    if (!connected) {
        return;
    }

    if (key.isMedia()) {
        const uint16_t usage = key.code();
        uint8_t down[] = {static_cast<uint8_t>(usage), static_cast<uint8_t>(usage >> 8)};
        hidMediaReportChar->setValue(down, sizeof(down));
        hidMediaReportChar->notify();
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

    hidReportChar->setValue(report, sizeof(report));
    hidReportChar->notify();
}

void BleKey::release(Key key) {
    if (!connected) {
        return;
    }

    if (key.isMedia()) {
        uint8_t up[] = {0, 0};
        hidMediaReportChar->setValue(up, sizeof(up));
        hidMediaReportChar->notify();
        return;
    }

    uint8_t empty[8] = {};
    hidReportChar->setValue(empty, sizeof(empty));
    hidReportChar->notify();
}

void BleKey::tap(Key key) {
    press(key);
    delay(10);
    release(key);
}

bool BleKey::isConnected() const {
    return _active && connected;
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
