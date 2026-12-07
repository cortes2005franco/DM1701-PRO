#include "display_controller.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    dm_display_controller_t c;
    assert(!dm_display_controller_open((void*)0,(dm_display_preferences_t){50,20,15}));
    assert(dm_display_controller_open(&c,(dm_display_preferences_t){50,20,15}));
    dm_display_controller_tick(&c,15000u);
    assert(!c.idle.lit);
    dm_display_controller_key(&c,DM_UI_OK);
    assert(c.idle.lit && !c.menu.editing);
    dm_display_controller_key(&c,DM_UI_DOWN);
    dm_display_controller_key(&c,DM_UI_DOWN);
    assert(c.menu.row==DM_UI_TIMEOUT);
    dm_display_controller_key(&c,DM_UI_OK);
    dm_display_controller_key(&c,DM_UI_UP);
    assert(c.menu.draft.timeout_seconds==30 && c.idle.timeout_s==15);
    dm_display_controller_key(&c,DM_UI_BACK);
    assert(c.menu.saved.timeout_seconds==15 && c.idle.timeout_s==15);
    dm_display_controller_key(&c,DM_UI_OK);
    dm_display_controller_key(&c,DM_UI_UP);
    dm_display_controller_key(&c,DM_UI_OK);
    assert(c.menu.saved.timeout_seconds==30 && c.idle.timeout_s==30);
    dm_display_controller_tick(&c,29999u);
    assert(c.idle.lit && c.idle.remaining_ms==1);
    dm_display_controller_tick(&c,1);
    assert(!c.idle.lit);
    dm_display_controller_key(&c,DM_UI_BACK);
    assert(c.menu.open && c.idle.lit);
    uint8_t record[DM_DISPLAY_RECORD_BYTES];
    dm_display_controller_t restored;
    dm_display_controller_key(&c,DM_UI_OK);
    dm_display_controller_key(&c,DM_UI_DOWN);
    assert(c.menu.draft.timeout_seconds==15 && c.menu.saved.timeout_seconds==30);
    assert(dm_display_controller_export(&c,record));
    assert(dm_display_controller_restore(&restored,record));
    assert(restored.menu.saved.timeout_seconds==30 && restored.idle.timeout_s==30 && !restored.menu.editing);
    dm_display_controller_key(&c,DM_UI_OK);
    assert(dm_display_controller_export(&c,record));
    assert(dm_display_controller_restore(&restored,record));
    assert(restored.menu.saved.timeout_seconds==15 && restored.idle.timeout_s==15);
    record[4]^=1;
    assert(!dm_display_controller_restore(&restored,record));
    assert(restored.menu.saved.day_percent==50 && restored.menu.saved.night_percent==20 && restored.idle.timeout_s==15 && restored.idle.lit);
    assert(!dm_display_controller_restore(&restored,0));
    assert(!dm_display_controller_restore(0,record));
    assert(!dm_display_controller_export(0,record));
    assert(!dm_display_controller_export(&c,0));
    puts("Display controller integration and restore scenarios passed.");
    return 0;
}
