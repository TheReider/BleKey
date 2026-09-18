// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#pragma once

#include <stdint.h>

class Key {
public:
    constexpr Key() : _media(false), _code(0) {}
    constexpr Key(uint8_t keyboardUsage) : _media(false), _code(keyboardUsage) {}

    static constexpr Key media(uint16_t consumerUsage) {
        return Key(true, consumerUsage);
    }

    bool isMedia() const { return _media; }
    uint16_t code() const { return _code; }

private:
    constexpr Key(bool media, uint16_t code) : _media(media), _code(code) {}

    bool _media;
    uint16_t _code;
};
