/* SPDX-License-Identifier: MIT */
#include "settings.h"
#include "display_preferences.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const dm_settings_t s = {75, 30, false};
    const dm_display_preferences_t p = {80, 25, 20};
    uint8_t settings[32] = {0}, display[32] = {0};
    assert(dm_settings_encode(&s, settings));
    assert(dm_display_encode(p, display));
    for (size_t n = 0; n <= sizeof settings; ++n) {
        dm_settings_t out;
        dm_display_preferences_t dout;
        bool a = dm_settings_decode_sized(settings, n, &out);
        bool b = dm_display_decode_sized(display, n, &dout);
        assert(a == (n == DM_SETTINGS_BYTES));
        assert(b == (n == DM_DISPLAY_RECORD_BYTES));
        assert(out.brightness == (a ? 75 : 50));
        assert(out.timeout_s == (a ? 30 : 15));
        assert(out.spanish == !a);
        assert(dout.day_percent == (b ? 80 : 50));
        assert(dout.night_percent == (b ? 25 : 20));
        assert(dout.timeout_seconds == (b ? 20 : 15));
    }
    dm_settings_t out;
    dm_display_preferences_t dout;
    assert(!dm_settings_decode_sized(NULL, DM_SETTINGS_BYTES, &out));
    assert(!dm_display_decode_sized(NULL, DM_DISPLAY_RECORD_BYTES, &dout));
    assert(!dm_settings_decode_sized(settings, DM_SETTINGS_BYTES, NULL));
    assert(!dm_display_decode_sized(display, DM_DISPLAY_RECORD_BYTES, NULL));
    puts("66 length checks and 4 null checks passed");
    return 0;
}
