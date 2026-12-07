#ifndef DM_DISPLAY_PREFERENCES_H
#define DM_DISPLAY_PREFERENCES_H
#include <stdbool.h>
#include <stdint.h>

/* Independent UI model. Not a native OpenGD77 structure or a hardware driver. */
typedef struct {
    uint8_t day_percent;
    uint8_t night_percent;
    uint8_t timeout_seconds;
} dm_display_preferences_t;

/* Zero timeout means no automatic screen timeout.
 * Reject invalid inputs without changing the previous value.
 */
static inline bool dm_display_preferences_set(dm_display_preferences_t *out,
                                              int day, int night, int timeout)
{
    if (!out || day < 1 || day > 100 || night < 1 || night > 100 ||
        timeout < 0 || timeout > 30 || timeout % 5 != 0)
        return false;
    *out = (dm_display_preferences_t){
        (uint8_t)day, (uint8_t)night, (uint8_t)timeout
    };
    return true;
}
#endif
