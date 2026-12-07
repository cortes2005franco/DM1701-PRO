/* SPDX-License-Identifier: MIT */
#include "settings.h"
#include "display_preferences.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    dm_settings_t s;
    uint8_t record[DM_SETTINGS_BYTES];
    if (dm_settings_decode_sized(data, size, &s)) {
        assert(s.brightness <= 100 && s.timeout_s >= 5 && s.timeout_s <= 120);
        assert(dm_settings_encode(&s, record));
        assert(memcmp(data, record, sizeof record) == 0);
    } else {
        assert(s.brightness == 50 && s.timeout_s == 15 && s.spanish);
    }
    dm_display_preferences_t p;
    uint8_t display[DM_DISPLAY_RECORD_BYTES];
    if (dm_display_decode_sized(data, size, &p)) {
        assert(dm_display_encode(p, display));
        assert(memcmp(data, display, sizeof display) == 0);
    } else {
        assert(p.day_percent == 50 && p.night_percent == 20 && p.timeout_seconds == 15);
    }
    if (size < 6) return 0;
    s = (dm_settings_t){data[0], data[1], (data[2] & 1u) != 0};
    if (dm_settings_encode(&s, record)) {
        dm_settings_t restored;
        assert(dm_settings_decode(record, &restored));
        assert(s.brightness == restored.brightness && s.timeout_s == restored.timeout_s && s.spanish == restored.spanish);
    }
    p = (dm_display_preferences_t){data[3], data[4], data[5]};
    if (dm_display_encode(p, display)) {
        dm_display_preferences_t restored;
        assert(dm_display_decode(display, &restored));
        assert(p.day_percent == restored.day_percent && p.night_percent == restored.night_percent && p.timeout_seconds == restored.timeout_seconds);
    }
    return 0;
}
