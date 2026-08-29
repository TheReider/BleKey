// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#pragma once

#include <stddef.h>
#include <stdint.h>

namespace profile {

    constexpr uint16_t APPEARANCE_HID_KEYBOARD = 0x03C1;

    constexpr uint8_t REPORT_ID_KEYBOARD = 1;
    constexpr uint8_t REPORT_ID_MEDIA    = 2;

    // PnP ID (DIS 0x2A50): host identifies vendor/product. Source 0x02 = USB VID.
    constexpr uint8_t  PNP_VENDOR_ID_SOURCE = 0x02;
    constexpr uint16_t PNP_VENDOR_ID        = 0x303A; // Espressif
    constexpr uint16_t PNP_PRODUCT_ID       = 0x0001;
    constexpr uint16_t PNP_VERSION          = 0x0100;

    const uint8_t kReportMap[] = {
        0x05, 0x01,       // Usage Page (Generic Desktop)
        0x09, 0x06,       // Usage (Keyboard)
        0xA1, 0x01,       // Collection (Application)
        0x85, REPORT_ID_KEYBOARD, //   Report ID (1)
        0x05, 0x07,       //   Usage Page (Keyboard)
        0x19, 0xE0,       //   Usage Minimum (Left Control)
        0x29, 0xE7,       //   Usage Maximum (Right GUI)
        0x15, 0x00,       //   Logical Minimum (0)
        0x25, 0x01,       //   Logical Maximum (1)
        0x75, 0x01,       //   Report Size (1)
        0x95, 0x08,       //   Report Count (8) — modifiers
        0x81, 0x02,       //   Input (Data, Variable, Absolute)
        0x95, 0x01,       //   Report Count (1)
        0x75, 0x08,       //   Report Size (8) — reserved byte
        0x81, 0x01,       //   Input (Constant)
        0x95, 0x06,       //   Report Count (6)
        0x75, 0x08,       //   Report Size (8) — key slots
        0x15, 0x00,       //   Logical Minimum (0)
        0x25, 0x73,       //   Logical Maximum (115) — through F24
        0x05, 0x07,       //   Usage Page (Keyboard)
        0x19, 0x00,       //   Usage Minimum (0)
        0x29, 0x73,       //   Usage Maximum (115) — through F24
        0x81, 0x00,       //   Input (Data, Array)
        0xC0,             // End Collection

        // Consumer Control: one 16-bit usage per report
        0x05, 0x0C,       // Usage Page (Consumer)
        0x09, 0x01,       // Usage (Consumer Control)
        0xA1, 0x01,       // Collection (Application)
        0x85, REPORT_ID_MEDIA, //   Report ID (2)
        0x05, 0x0C,       //   Usage Page (Consumer)
        0x16, 0x00, 0x00, //   Logical Minimum (0)
        0x26, 0xFF, 0x03, //   Logical Maximum (0x03FF)
        0x75, 0x10,       //   Report Size (16)
        0x95, 0x01,       //   Report Count (1)
        0x1A, 0x00, 0x00, //   Usage Minimum (0)
        0x2A, 0xFF, 0x03, //   Usage Maximum (0x03FF)
        0x81, 0x00,       //   Input (Data, Array)
        0xC0,             // End Collection
    };

    const size_t kReportMapSize = sizeof(kReportMap);

} // namespace profile
