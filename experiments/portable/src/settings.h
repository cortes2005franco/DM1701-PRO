#ifndef DM1701_SETTINGS_H
#define DM1701_SETTINGS_H
#include <stdint.h>
#include <stdbool.h>
#define DM_SETTINGS_BYTES 16u
/* Portable preferences only: no RF, PTT or physical storage access. */
typedef struct { uint8_t brightness; uint8_t timeout_s; bool spanish; } dm_settings_t;
void dm_settings_defaults(dm_settings_t *out);
bool dm_settings_encode(const dm_settings_t *s, uint8_t out[DM_SETTINGS_BYTES]);
bool dm_settings_decode(const uint8_t in[DM_SETTINGS_BYTES], dm_settings_t *out);
#endif
