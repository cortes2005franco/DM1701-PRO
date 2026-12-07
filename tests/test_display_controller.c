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
    puts("Display controller integration scenarios passed.");
    return 0;
}
