#ifndef DM_DISPLAY_MENU_H
#define DM_DISPLAY_MENU_H
#include "display_preferences.h"

/* Logical menu events only. No physical key mapping or device access. */
typedef enum { DM_UI_UP, DM_UI_DOWN, DM_UI_OK, DM_UI_BACK } dm_ui_event;
typedef enum { DM_UI_DAY, DM_UI_NIGHT, DM_UI_TIMEOUT, DM_UI_ROWS } dm_ui_row;
typedef struct {
    dm_display_preferences_t saved, draft;
    dm_ui_row row;
    bool open, editing;
} dm_display_menu_t;

static inline void dm_display_menu_open(dm_display_menu_t *m,
                                       dm_display_preferences_t initial)
{
    if (!m) return;
    dm_display_preferences_t p = {50,20,15};
    dm_display_preferences_set(&p,initial.day_percent,initial.night_percent,initial.timeout_seconds);
    *m=(dm_display_menu_t){p,p,DM_UI_DAY,true,false};
}

static inline void dm_display_menu_event(dm_display_menu_t *m, dm_ui_event e)
{
    if (!m || !m->open) return;
    if (e==DM_UI_BACK) {
        if (m->editing) { m->draft=m->saved; m->editing=false; }
        else m->open=false;
        return;
    }
    if (e==DM_UI_OK) {
        if (m->editing) { m->saved=m->draft; m->editing=false; }
        else { m->draft=m->saved; m->editing=true; }
        return;
    }
    if (e!=DM_UI_UP && e!=DM_UI_DOWN) return;
    int delta=e==DM_UI_UP?1:-1;
    if (!m->editing) {
        m->row=(dm_ui_row)(((int)m->row+(int)DM_UI_ROWS-delta)%(int)DM_UI_ROWS);
        return;
    }
    if (m->row==DM_UI_TIMEOUT) {
        static const uint8_t choices[]={0,5,15,30};
        if(delta>0) {
            for(unsigned i=0;i<4;i++)
                if(choices[i]>m->draft.timeout_seconds) {
                    m->draft.timeout_seconds=choices[i]; break;
                }
        } else {
            for(int i=3;i>=0;i--)
                if(choices[i]<m->draft.timeout_seconds) {
                    m->draft.timeout_seconds=choices[i]; break;
                }
        }
    } else {
        uint8_t *v=m->row==DM_UI_DAY?&m->draft.day_percent:&m->draft.night_percent;
        int n=(int)*v+delta;
        if(n>=1 && n<=100) *v=(uint8_t)n;
    }
}
#endif
