// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#pragma once

#include "Key.h"

// HID Consumer Control usages (Usage Page 0x0C).

constexpr Key KEY_MEDIA_POWER = Key::media(0x0030);
constexpr Key KEY_MEDIA_SLEEP = Key::media(0x0032);

constexpr Key KEY_MEDIA_MENU = Key::media(0x0040);
constexpr Key KEY_MEDIA_MENU_PICK = Key::media(0x0041);
constexpr Key KEY_MEDIA_MENU_UP = Key::media(0x0042);
constexpr Key KEY_MEDIA_MENU_DOWN = Key::media(0x0043);
constexpr Key KEY_MEDIA_MENU_LEFT = Key::media(0x0044);
constexpr Key KEY_MEDIA_MENU_RIGHT = Key::media(0x0045);
constexpr Key KEY_MEDIA_MENU_ESCAPE = Key::media(0x0046);

constexpr Key KEY_MEDIA_BRIGHTNESS_UP = Key::media(0x006F);
constexpr Key KEY_MEDIA_BRIGHTNESS_DOWN = Key::media(0x0070);

constexpr Key KEY_MEDIA_PLAY = Key::media(0x00B0);
constexpr Key KEY_MEDIA_PAUSE = Key::media(0x00B1);
constexpr Key KEY_MEDIA_RECORD = Key::media(0x00B2);
constexpr Key KEY_MEDIA_FAST_FORWARD = Key::media(0x00B3);
constexpr Key KEY_MEDIA_REWIND = Key::media(0x00B4);
constexpr Key KEY_MEDIA_NEXT_TRACK = Key::media(0x00B5);
constexpr Key KEY_MEDIA_PREVIOUS_TRACK = Key::media(0x00B6);
constexpr Key KEY_MEDIA_STOP = Key::media(0x00B7);
constexpr Key KEY_MEDIA_EJECT = Key::media(0x00B8);
constexpr Key KEY_MEDIA_RANDOM_PLAY = Key::media(0x00B9);
constexpr Key KEY_MEDIA_REPEAT = Key::media(0x00BC);
constexpr Key KEY_MEDIA_PLAY_PAUSE = Key::media(0x00CD);

constexpr Key KEY_MEDIA_MUTE = Key::media(0x00E2);
constexpr Key KEY_MEDIA_BASS_BOOST = Key::media(0x00E3);
constexpr Key KEY_MEDIA_LOUDNESS = Key::media(0x00E5);
constexpr Key KEY_MEDIA_VOLUME_INCREMENT = Key::media(0x00E7);
constexpr Key KEY_MEDIA_VOLUME_DECREMENT = Key::media(0x00E8);
constexpr Key KEY_MEDIA_VOLUME_UP = Key::media(0x00E9);
constexpr Key KEY_MEDIA_VOLUME_DOWN = Key::media(0x00EA);

constexpr Key KEY_MEDIA_CONSUMER_CONTROL_CONFIGURATION = Key::media(0x0183);
constexpr Key KEY_MEDIA_EMAIL_READER = Key::media(0x018A);
constexpr Key KEY_MEDIA_CALCULATOR = Key::media(0x0192);
constexpr Key KEY_MEDIA_LOCAL_MACHINE_BROWSER = Key::media(0x0194);

constexpr Key KEY_MEDIA_WWW_SEARCH = Key::media(0x0221);
constexpr Key KEY_MEDIA_WWW_HOME = Key::media(0x0223);
constexpr Key KEY_MEDIA_WWW_BACK = Key::media(0x0224);
constexpr Key KEY_MEDIA_WWW_FORWARD = Key::media(0x0225);
constexpr Key KEY_MEDIA_WWW_STOP = Key::media(0x0226);
constexpr Key KEY_MEDIA_WWW_REFRESH = Key::media(0x0227);
constexpr Key KEY_MEDIA_WWW_BOOKMARKS = Key::media(0x022A);
