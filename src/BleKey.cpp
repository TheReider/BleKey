// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#include "BleKey.h"

#include "internal/Profile.h"

#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>

namespace {

    BLEServer*         server             = nullptr;
    BLECharacteristic* batteryLevelChar   = nullptr;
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

    void createBatteryService(uint8_t* battery) {
        BLEService* batteryService = server->createService(profile::UUID_BATTERY_SERVICE);
        batteryLevelChar = batteryService->createCharacteristic(profile::UUID_BATTERY_LEVEL, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
        batteryLevelChar->addDescriptor(new BLE2902());
        batteryLevelChar->setValue(battery, 1);
        batteryService->start();
    }

    void createHidService() {
        BLEService* hidService = server->createService(profile::UUID_HID_SERVICE);

        BLECharacteristic* hidInfo = hidService->createCharacteristic(profile::UUID_HID_INFORMATION, BLECharacteristic::PROPERTY_READ);
        const uint8_t hidInfoValue[] = {0x11, 0x01, 0x00, 0x03};
        hidInfo->setValue(hidInfoValue, sizeof(hidInfoValue));

        BLECharacteristic* reportMap = hidService->createCharacteristic(profile::UUID_HID_REPORT_MAP, BLECharacteristic::PROPERTY_READ);
        reportMap->setValue(profile::kReportMap, profile::kReportMapSize);

        hidService->createCharacteristic(profile::UUID_HID_CONTROL_POINT, BLECharacteristic::PROPERTY_WRITE_NR);

        hidReportChar = profile::createInputReport(hidService, profile::REPORT_ID_KEYBOARD);
        hidMediaReportChar = profile::createInputReport(hidService, profile::REPORT_ID_MEDIA);

        hidService->start();
    }

    void startAdvertising() {
        BLEAdvertising* advertising = BLEDevice::getAdvertising();
        advertising->setAppearance(profile::APPEARANCE_HID_KEYBOARD);
        advertising->addServiceUUID(profile::UUID_HID_SERVICE);
        advertising->addServiceUUID(profile::UUID_BATTERY_SERVICE);
        advertising->setScanResponse(true);
        BLEDevice::startAdvertising();
    }

} // namespace

bool BleKey::begin(const char* deviceName) {
    if (_active) {
        return true;
    }

    BLEDevice::init(deviceName);
    server = BLEDevice::createServer();
    server->setCallbacks(new ServerCallbacks());
    createBatteryService(&_battery);
    createHidService();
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
    batteryLevelChar   = nullptr;
    hidReportChar      = nullptr;
    hidMediaReportChar = nullptr;
    connected          = false;
    _active            = false;
}

bool BleKey::isConnected() const {
    return _active && connected;
}

void BleKey::setBatteryLevel(uint8_t percent) {
    if (percent > 100) {
        percent = 100;
    }
    _battery = percent;

    if (batteryLevelChar != nullptr) {
        batteryLevelChar->setValue(&_battery, 1);
        if (connected) {
            batteryLevelChar->notify();
        }
    }
}
