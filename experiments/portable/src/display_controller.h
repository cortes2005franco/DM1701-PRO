#ifndef DM_DISPLAY_CONTROLLER_H
#define DM_DISPLAY_CONTROLLER_H
#include "display_menu.h"
#include "display_idle.h"

/* Standalone UI model: no physical display, radio, or storage access. */
typedef struct {
    dm_display_menu_t menu;
    dm_display_idle_t idle;
} dm_display_controller_t;

static inline bool dm_display_controller_open(dm_display_controller_t *c,
                                               dm_display_preferences_t p)
{
    if (!c) return false;
    dm_display_menu_open(&c->menu,p);
    return dm_display_idle_configure(&c->idle,c->menu.saved.timeout_seconds);
}
static inline void dm_display_controller_key(dm_display_controller_t *c, dm_ui_event e)
{
    if (!c || (e!=DM_UI_UP && e!=DM_UI_DOWN && e!=DM_UI_OK && e!=DM_UI_BACK)) return;
    bool was_lit=c->idle.lit;
    dm_display_idle_wake(&c->idle,DM_DISPLAY_BUTTON);
    /* First key after darkness only wakes the simulated screen. */
    if (!was_lit) return;
    uint8_t old=c->menu.saved.timeout_seconds;
    dm_display_menu_event(&c->menu,e);
    if (old!=c->menu.saved.timeout_seconds)
        dm_display_idle_configure(&c->idle,c->menu.saved.timeout_seconds);
}
static inline void dm_display_controller_tick(dm_display_controller_t *c,uint32_t ms)
{
    if(c) dm_display_idle_tick(&c->idle,ms);
}
/* Export only committed values. The caller owns the byte buffer. */
static inline bool dm_display_controller_export(const dm_display_controller_t *c,
                                                  uint8_t record[DM_DISPLAY_RECORD_BYTES])
{
    return c && dm_display_encode(c->menu.saved,record);
}
/* On a corrupt or missing record, open with defaults and report false. */
static inline bool dm_display_controller_restore(dm_display_controller_t *c,
                                                   const uint8_t record[DM_DISPLAY_RECORD_BYTES])
{
    if(!c) return false;
    dm_display_preferences_t p;
    bool valid=dm_display_decode(record,&p);
    bool opened=dm_display_controller_open(c,p);
    return valid && opened;
}
#endif
