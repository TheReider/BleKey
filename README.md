# ESP32 BleKey

Turn an ESP32 into a **Bluetooth Low Energy HID keyboard**. Use it for macro pads, stream-deck style controllers, media knobs, foot switches and anything else that should "press a key" wirelessly.

```cpp
#include <BleKey.h>

BleKey keyboard;

void setup() {
    keyboard.begin("ESP32 BleKey");
}

void loop() {
    if (keyboard.isConnected()) {
        keyboard.tap(KEY_MEDIA_VOLUME_UP);
        delay(2000);
    }
}
```

## Why BleKey?

- **No extra dependencies:** uses the BLE library that ships with Arduino-ESP32. No NimBLE or other libraries to install.
- **One `Key` type for everything:** normal keys, modifiers and consumer/media keys all go through the same `press` / `release` / `tap` calls.
- **F13–F24 included:** keys no real keyboard has, ideal for binding macros in OBS, AutoHotkey, Stream Deck software or your OS without colliding with existing shortcuts.
- **Key names at runtime:** `parseKeyName("KEY_F13", key)` and `keyName(key)` turn keys into strings and back. Store bindings in flash, send them over Serial or a web UI, and remap your device without reflashing.
- **Battery Service:** report the charge level to the host.
- **Small and readable:** a handful of methods, MIT licensed.

## Works with

Pairs as a standard BLE keyboard with Windows, macOS, Linux, Android and iOS.

Requires an ESP32 with Bluetooth LE and the [Arduino-ESP32](https://github.com/espressif/arduino-esp32) core **4.x** (tested with 4.0.0).

> **Using core 3.x?** Install version **0.1.0** of this library (Library Manager: pick 0.1.0 from the version dropdown, or download the [0.1.0 release](https://github.com/TheReider/BleKey/releases/tag/0.1.0)).

## Installation

### Arduino IDE (ZIP)

1. Install the [ESP32 board support](https://github.com/espressif/arduino-esp32#installation-instructions) in the Arduino IDE.
2. On GitHub, choose **Code → Download ZIP**.
3. In the Arduino IDE: **Sketch → Include Library → Add .ZIP Library…** and select the ZIP.
4. Open **File → Examples → ESP32 BleKey → BleConnection**.

### Manual

Clone this repository into your Arduino `libraries` folder:

```
git clone https://github.com/TheReider/BleKey.git
```

## Usage

1. Call `begin()` with the name the device should advertise.
2. Pair it in the host's Bluetooth settings.
3. Send keys with `tap()`, or `press()` / `release()` to hold them.

### Configurable bindings

Key names make it easy to keep bindings outside the code, e.g. received over Serial:

```cpp
Key binding = KEY_F13;

void loop() {
    if (Serial.available()) {
        String name = Serial.readStringUntil('\n');
        name.trim();
        Key parsed;
        if (parseKeyName(name.c_str(), parsed)) {
            binding = parsed;                // e.g. "KEY_MEDIA_PLAY_PAUSE"
            Serial.println(keyName(binding));
        }
    }
}
```

## Examples

| Example | What it shows |
| --- | --- |
| [`BleConnection`](examples/BleConnection) | Start advertising and log connect / disconnect. |
| [`VolumeToggle`](examples/VolumeToggle) | Send volume up / down every two seconds. |

## API

| Method | Description |
| --- | --- |
| `bool begin(const char* deviceName = "ESP32 BleKey")` | Starts BLE, HID and battery services, and advertising. |
| `void end(bool releaseMemory = false)` | Stops BLE. Call `begin()` again to restart. With `true`, the Bluetooth controller RAM is freed for other use, and BLE cannot be restarted until the ESP32 reboots. |
| `bool isConnected() const` | `true` while a host is connected. |
| `void setBatteryLevel(uint8_t percent)` | Battery level 0–100. Notifies the host when connected. |
| `void setSecureConnections(bool enable)` | Use LE Secure Connections for pairing (default: `true`). Set to `false` only for old hosts that cannot pair otherwise. Call before `begin()`. |
| `void press(Key key)` | Sends a key-down report (`KEY_RETURN`, `KEY_MEDIA_VOLUME_UP`, …). |
| `void release(Key key)` | Sends an empty report for that key type. |
| `void tap(Key key)` | `press`, 10 ms, `release`. |

`Key` defaults to unbound (`code` 0). Included via `BleKey.h`:

| Function | Description |
| --- | --- |
| `bool parseKeyName(const char* name, Key& key)` | Fills `key` from `"KEY_RETURN"`, `"KEY_MEDIA_MUTE"`, `"none"`, or `""`. Returns `false` for unknown names. |
| `const char* keyName(Key key)` | Canonical name, or `""` if unbound. |

Available key constants are listed in [`src/internal/Keys.h`](src/internal/Keys.h) and [`src/internal/MediaKeys.h`](src/internal/MediaKeys.h).

## Contributing

Bug reports, feature requests and pull requests are welcome. Please open an [issue](https://github.com/TheReider/BleKey/issues).

## License

[MIT](LICENSE) © 2026 TheReider
