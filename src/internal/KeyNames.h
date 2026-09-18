// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#pragma once

#include "Key.h"

// Parses names used by sketches and the Web Serial UI:
// "KEY_F13", "KEY_MEDIA_MUTE", "none", or "".
bool parseKeyName(const char* name, Key& key);

// Reverse lookup. Empty string means unbound.
const char* keyName(Key key);
