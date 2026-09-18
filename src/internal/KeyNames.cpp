// Copyright (c) 2026 TheReider
// SPDX-License-Identifier: MIT

#include "KeyNames.h"

#include "Keys.h"
#include "MediaKeys.h"

#include <string.h>

namespace {

struct NamedKey {
    const char* name;
    bool media;
    uint16_t code;
};

const NamedKey kNamedKeys[] = {
    {"KEY_LEFT_CTRL", false, KEY_LEFT_CTRL},
    {"KEY_LEFT_SHIFT", false, KEY_LEFT_SHIFT},
    {"KEY_LEFT_ALT", false, KEY_LEFT_ALT},
    {"KEY_LEFT_GUI", false, KEY_LEFT_GUI},
    {"KEY_RIGHT_CTRL", false, KEY_RIGHT_CTRL},
    {"KEY_RIGHT_SHIFT", false, KEY_RIGHT_SHIFT},
    {"KEY_RIGHT_ALT", false, KEY_RIGHT_ALT},
    {"KEY_RIGHT_GUI", false, KEY_RIGHT_GUI},

    {"KEY_UP_ARROW", false, KEY_UP_ARROW},
    {"KEY_DOWN_ARROW", false, KEY_DOWN_ARROW},
    {"KEY_LEFT_ARROW", false, KEY_LEFT_ARROW},
    {"KEY_RIGHT_ARROW", false, KEY_RIGHT_ARROW},
    {"KEY_BACKSPACE", false, KEY_BACKSPACE},
    {"KEY_TAB", false, KEY_TAB},
    {"KEY_RETURN", false, KEY_RETURN},
    {"KEY_ESC", false, KEY_ESC},
    {"KEY_INSERT", false, KEY_INSERT},
    {"KEY_PRTSC", false, KEY_PRTSC},
    {"KEY_DELETE", false, KEY_DELETE},
    {"KEY_PAGE_UP", false, KEY_PAGE_UP},
    {"KEY_PAGE_DOWN", false, KEY_PAGE_DOWN},
    {"KEY_HOME", false, KEY_HOME},
    {"KEY_END", false, KEY_END},
    {"KEY_CAPS_LOCK", false, KEY_CAPS_LOCK},

    {"KEY_A", false, KEY_A},
    {"KEY_B", false, KEY_B},
    {"KEY_C", false, KEY_C},
    {"KEY_D", false, KEY_D},
    {"KEY_E", false, KEY_E},
    {"KEY_F", false, KEY_F},
    {"KEY_G", false, KEY_G},
    {"KEY_H", false, KEY_H},
    {"KEY_I", false, KEY_I},
    {"KEY_J", false, KEY_J},
    {"KEY_K", false, KEY_K},
    {"KEY_L", false, KEY_L},
    {"KEY_M", false, KEY_M},
    {"KEY_N", false, KEY_N},
    {"KEY_O", false, KEY_O},
    {"KEY_P", false, KEY_P},
    {"KEY_Q", false, KEY_Q},
    {"KEY_R", false, KEY_R},
    {"KEY_S", false, KEY_S},
    {"KEY_T", false, KEY_T},
    {"KEY_U", false, KEY_U},
    {"KEY_V", false, KEY_V},
    {"KEY_W", false, KEY_W},
    {"KEY_X", false, KEY_X},
    {"KEY_Y", false, KEY_Y},
    {"KEY_Z", false, KEY_Z},

    {"KEY_1", false, KEY_1},
    {"KEY_2", false, KEY_2},
    {"KEY_3", false, KEY_3},
    {"KEY_4", false, KEY_4},
    {"KEY_5", false, KEY_5},
    {"KEY_6", false, KEY_6},
    {"KEY_7", false, KEY_7},
    {"KEY_8", false, KEY_8},
    {"KEY_9", false, KEY_9},
    {"KEY_0", false, KEY_0},

    {"KEY_F1", false, KEY_F1},
    {"KEY_F2", false, KEY_F2},
    {"KEY_F3", false, KEY_F3},
    {"KEY_F4", false, KEY_F4},
    {"KEY_F5", false, KEY_F5},
    {"KEY_F6", false, KEY_F6},
    {"KEY_F7", false, KEY_F7},
    {"KEY_F8", false, KEY_F8},
    {"KEY_F9", false, KEY_F9},
    {"KEY_F10", false, KEY_F10},
    {"KEY_F11", false, KEY_F11},
    {"KEY_F12", false, KEY_F12},
    {"KEY_F13", false, KEY_F13},
    {"KEY_F14", false, KEY_F14},
    {"KEY_F15", false, KEY_F15},
    {"KEY_F16", false, KEY_F16},
    {"KEY_F17", false, KEY_F17},
    {"KEY_F18", false, KEY_F18},
    {"KEY_F19", false, KEY_F19},
    {"KEY_F20", false, KEY_F20},
    {"KEY_F21", false, KEY_F21},
    {"KEY_F22", false, KEY_F22},
    {"KEY_F23", false, KEY_F23},
    {"KEY_F24", false, KEY_F24},

    {"KEY_NUM_0", false, KEY_NUM_0},
    {"KEY_NUM_1", false, KEY_NUM_1},
    {"KEY_NUM_2", false, KEY_NUM_2},
    {"KEY_NUM_3", false, KEY_NUM_3},
    {"KEY_NUM_4", false, KEY_NUM_4},
    {"KEY_NUM_5", false, KEY_NUM_5},
    {"KEY_NUM_6", false, KEY_NUM_6},
    {"KEY_NUM_7", false, KEY_NUM_7},
    {"KEY_NUM_8", false, KEY_NUM_8},
    {"KEY_NUM_9", false, KEY_NUM_9},
    {"KEY_NUM_SLASH", false, KEY_NUM_SLASH},
    {"KEY_NUM_ASTERISK", false, KEY_NUM_ASTERISK},
    {"KEY_NUM_MINUS", false, KEY_NUM_MINUS},
    {"KEY_NUM_PLUS", false, KEY_NUM_PLUS},
    {"KEY_NUM_ENTER", false, KEY_NUM_ENTER},
    {"KEY_NUM_PERIOD", false, KEY_NUM_PERIOD},

    {"KEY_MEDIA_POWER", true, KEY_MEDIA_POWER.code()},
    {"KEY_MEDIA_SLEEP", true, KEY_MEDIA_SLEEP.code()},
    {"KEY_MEDIA_MENU", true, KEY_MEDIA_MENU.code()},
    {"KEY_MEDIA_MENU_PICK", true, KEY_MEDIA_MENU_PICK.code()},
    {"KEY_MEDIA_MENU_UP", true, KEY_MEDIA_MENU_UP.code()},
    {"KEY_MEDIA_MENU_DOWN", true, KEY_MEDIA_MENU_DOWN.code()},
    {"KEY_MEDIA_MENU_LEFT", true, KEY_MEDIA_MENU_LEFT.code()},
    {"KEY_MEDIA_MENU_RIGHT", true, KEY_MEDIA_MENU_RIGHT.code()},
    {"KEY_MEDIA_MENU_ESCAPE", true, KEY_MEDIA_MENU_ESCAPE.code()},
    {"KEY_MEDIA_BRIGHTNESS_UP", true, KEY_MEDIA_BRIGHTNESS_UP.code()},
    {"KEY_MEDIA_BRIGHTNESS_DOWN", true, KEY_MEDIA_BRIGHTNESS_DOWN.code()},
    {"KEY_MEDIA_PLAY", true, KEY_MEDIA_PLAY.code()},
    {"KEY_MEDIA_PAUSE", true, KEY_MEDIA_PAUSE.code()},
    {"KEY_MEDIA_RECORD", true, KEY_MEDIA_RECORD.code()},
    {"KEY_MEDIA_FAST_FORWARD", true, KEY_MEDIA_FAST_FORWARD.code()},
    {"KEY_MEDIA_REWIND", true, KEY_MEDIA_REWIND.code()},
    {"KEY_MEDIA_NEXT_TRACK", true, KEY_MEDIA_NEXT_TRACK.code()},
    {"KEY_MEDIA_PREVIOUS_TRACK", true, KEY_MEDIA_PREVIOUS_TRACK.code()},
    {"KEY_MEDIA_STOP", true, KEY_MEDIA_STOP.code()},
    {"KEY_MEDIA_EJECT", true, KEY_MEDIA_EJECT.code()},
    {"KEY_MEDIA_RANDOM_PLAY", true, KEY_MEDIA_RANDOM_PLAY.code()},
    {"KEY_MEDIA_REPEAT", true, KEY_MEDIA_REPEAT.code()},
    {"KEY_MEDIA_PLAY_PAUSE", true, KEY_MEDIA_PLAY_PAUSE.code()},
    {"KEY_MEDIA_MUTE", true, KEY_MEDIA_MUTE.code()},
    {"KEY_MEDIA_BASS_BOOST", true, KEY_MEDIA_BASS_BOOST.code()},
    {"KEY_MEDIA_LOUDNESS", true, KEY_MEDIA_LOUDNESS.code()},
    {"KEY_MEDIA_VOLUME_INCREMENT", true, KEY_MEDIA_VOLUME_INCREMENT.code()},
    {"KEY_MEDIA_VOLUME_DECREMENT", true, KEY_MEDIA_VOLUME_DECREMENT.code()},
    {"KEY_MEDIA_VOLUME_UP", true, KEY_MEDIA_VOLUME_UP.code()},
    {"KEY_MEDIA_VOLUME_DOWN", true, KEY_MEDIA_VOLUME_DOWN.code()},
    {"KEY_MEDIA_CONSUMER_CONTROL_CONFIGURATION", true, KEY_MEDIA_CONSUMER_CONTROL_CONFIGURATION.code()},
    {"KEY_MEDIA_EMAIL_READER", true, KEY_MEDIA_EMAIL_READER.code()},
    {"KEY_MEDIA_CALCULATOR", true, KEY_MEDIA_CALCULATOR.code()},
    {"KEY_MEDIA_LOCAL_MACHINE_BROWSER", true, KEY_MEDIA_LOCAL_MACHINE_BROWSER.code()},
    {"KEY_MEDIA_WWW_SEARCH", true, KEY_MEDIA_WWW_SEARCH.code()},
    {"KEY_MEDIA_WWW_HOME", true, KEY_MEDIA_WWW_HOME.code()},
    {"KEY_MEDIA_WWW_BACK", true, KEY_MEDIA_WWW_BACK.code()},
    {"KEY_MEDIA_WWW_FORWARD", true, KEY_MEDIA_WWW_FORWARD.code()},
    {"KEY_MEDIA_WWW_STOP", true, KEY_MEDIA_WWW_STOP.code()},
    {"KEY_MEDIA_WWW_REFRESH", true, KEY_MEDIA_WWW_REFRESH.code()},
    {"KEY_MEDIA_WWW_BOOKMARKS", true, KEY_MEDIA_WWW_BOOKMARKS.code()},
};

}  // namespace

bool parseKeyName(const char* name, Key& key) {
    if (name == nullptr || name[0] == '\0' || strcmp(name, "none") == 0) {
        key = Key(0);
        return true;
    }

    for (const NamedKey& entry : kNamedKeys) {
        if (strcmp(name, entry.name) == 0) {
            key = entry.media ? Key::media(entry.code) : Key(static_cast<uint8_t>(entry.code));
            return true;
        }
    }
    return false;
}

const char* keyName(Key key) {
    if (!key.isMedia() && key.code() == 0) {
        return "";
    }

    for (const NamedKey& entry : kNamedKeys) {
        if (entry.media == key.isMedia() && entry.code == key.code()) {
            return entry.name;
        }
    }
    return "";
}
