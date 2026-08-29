# ESP32-BleKey

Arduino library for ESP32 that appears to the host as a Bluetooth Low Energy HID keyboard.

## Features

- Advertises as a HID keyboard with a standard keyboard report (through F24) and consumer/media reports
- Battery Service with notifiable charge level
- Connection status and configurable device name
- `press`, `release`, and `tap` for one keyboard or media key

## Requirements

- ESP32 board
- [Arduino-ESP32](https://github.com/espressif/arduino-esp32) with BLE enabled

## Installation

Place the library in your Arduino `libraries` folder:

```text
Arduino/libraries/ESP32-BleKey
```

Restart the Arduino IDE afterwards.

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

## License

[MIT](LICENSE) © 2026 TheReider
