# ESP32-BleKey

Arduino library for ESP32 that appears to the host as a Bluetooth Low Energy HID keyboard.

## Features

- Advertises as a HID keyboard with a standard keyboard report (through F24) and consumer/media reports
- Battery Service with notifiable charge level
- Connection status and configurable device name
- `press`, `release`, and `tap` for one keyboard or media key
- Parse and format key names (`KEY_F13`, `KEY_MEDIA_MUTE`, `none`) for sketches and serial UIs

## Requirements

- ESP32 board
- [Arduino-ESP32](https://github.com/espressif/arduino-esp32) with BLE enabled

## Installation

This library is **not** available in the Arduino Library Manager. Install it from a ZIP download:

1. Install the [ESP32 board support](https://github.com/espressif/arduino-esp32#installation-instructions) in the Arduino IDE (BLE enabled).
2. On GitHub, open this repository and choose **Code → Download ZIP**.
3. In the Arduino IDE: **Sketch → Include Library → Add .ZIP Library…** and select the downloaded ZIP file.
4. Open **File → Examples → ESP32 BleKey → BleConnection** to get started.

## Usage

```cpp
#include <BleKey.h>

BleKey keyboard;

void setup() {
    keyboard.begin("ESP32 BleKey");
    keyboard.setBatteryLevel(100);
}

void loop() {
    if (keyboard.isConnected()) {
        keyboard.tap(KEY_RETURN);
        delay(1000);
    }
}
```

Pair the advertised name in the host Bluetooth settings (default: `ESP32 BleKey`).

See `examples/BleConnection` for connect and disconnect logging, and `examples/VolumeToggle` for volume up/down every two seconds.

## API

| Method | Description |
| --- | --- |
| `bool begin(const char* deviceName = "ESP32 BleKey")` | Starts BLE, HID and battery services, and advertising. |
| `void end()` | Stops BLE. |
| `bool isConnected() const` | `true` while a host is connected. |
| `void setBatteryLevel(uint8_t percent)` | Battery level 0–100. Notifies the host when connected. |
| `void press(Key key)` | Sends a key-down report (`KEY_RETURN`, `KEY_MEDIA_VOLUME_UP`, …). |
| `void release(Key key)` | Sends an empty report for that key type. |
| `void tap(Key key)` | `press`, 10 ms, `release`. |

`Key` defaults to unbound (`code` 0). Included via `BleKey.h`:

| Function | Description |
| --- | --- |
| `bool parseKeyName(const char* name, Key& key)` | Fills `key` from `"KEY_RETURN"`, `"KEY_MEDIA_MUTE"`, `"none"`, or `""`. Returns `false` for unknown names. |
| `const char* keyName(Key key)` | Canonical name, or `""` if unbound. |

## License

[MIT](LICENSE) © 2026 TheReider
