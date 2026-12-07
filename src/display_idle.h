#ifndef DM_DISPLAY_IDLE_H
#define DM_DISPLAY_IDLE_H
#include <stdint.h>
#include <stdbool.h>

/* UI model only. No hardware, RF, or power control. */
typedef enum {
    DM_DISPLAY_BUTTON,
    DM_DISPLAY_VOLUME,
    DM_DISPLAY_ACTIVITY_DEMO
} dm_display_wake_t;

typedef struct {
    uint32_t remaining_ms;
    uint8_t timeout_s;
    bool lit;
} dm_display_idle_t;

static inline bool dm_display_idle_configure(dm_display_idle_t *s, int timeout)
{
    if (!s || (timeout!=0 && timeout!=5 && timeout!=15 && timeout!=30))
        return false;
    *s=(dm_display_idle_t){(uint32_t)timeout*1000u,(uint8_t)timeout,true};
    return true;
}

static inline void dm_display_idle_tick(dm_display_idle_t *s,uint32_t elapsed_ms)
{
    if (!s || !s->lit || s->timeout_s==0) return;
    if (elapsed_ms>=s->remaining_ms) {
        s->remaining_ms=0;
        s->lit=false;
    } else {
        s->remaining_ms-=elapsed_ms;
    }
}

static inline void dm_display_idle_wake(dm_display_idle_t *s,dm_display_wake_t event)
{
    if (!s || (event!=DM_DISPLAY_BUTTON && event!=DM_DISPLAY_VOLUME &&
               event!=DM_DISPLAY_ACTIVITY_DEMO)) return;
    s->remaining_ms=(uint32_t)s->timeout_s*1000u;
    s->lit=true;
}
#endif
