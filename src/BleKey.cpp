// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#include "BleKey.h"

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>

namespace {

    constexpr uint16_t UUID_BATTERY_SERVICE = 0x180F;
    constexpr uint16_t UUID_BATTERY_LEVEL   = 0x2A19;

    BLEServer*         server           = nullptr;
    BLECharacteristic* batteryLevelChar = nullptr;
    bool               connected      = false;

    class ServerCallbacks : public BLEServerCallbacks {
        void onConnect(BLEServer*) override {
            connected = true;
        }

        void onDisconnect(BLEServer* pServer) override {
            connected = false;
            pServer->startAdvertising();
        }
    };

} // namespace

bool BleKey::begin(const char* deviceName) {
    if (_active) {
        return true;
    }

    BLEDevice::init(deviceName);

    server = BLEDevice::createServer();
    server->setCallbacks(new ServerCallbacks());

    createBatteryService();
    startAdvertising();

    _active = true;
    return true;
}

void BleKey::createBatteryService() {
    BLEService* batteryService = server->createService(UUID_BATTERY_SERVICE);
    batteryLevelChar = batteryService->createCharacteristic(
        UUID_BATTERY_LEVEL,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
    batteryLevelChar->addDescriptor(new BLE2902());
    batteryLevelChar->setValue(&_battery, 1);
    batteryService->start();
}

void BleKey::startAdvertising() {
    BLEAdvertising* advertising = BLEDevice::getAdvertising();
    advertising->addServiceUUID(UUID_BATTERY_SERVICE);
    advertising->setScanResponse(true);
    BLEDevice::startAdvertising();
}

void BleKey::end() {
    if (!_active) {
        return;
    }

    BLEDevice::deinit(true);
    server           = nullptr;
    batteryLevelChar = nullptr;
    connected        = false;
    _active          = false;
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
