#ifndef DM_DISPLAY_PREFERENCES_H
#define DM_DISPLAY_PREFERENCES_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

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
/* Versioned standalone byte format. CRC detects accidental corruption only.
 * No filesystem, flash, device or native firmware storage is accessed. */
#define DM_DISPLAY_RECORD_BYTES 12u
static inline uint32_t dm_display_crc(const uint8_t *data)
{
    uint32_t crc=0xffffffffu;
    for(unsigned i=0;i<8;i++) {
        crc^=data[i];
        for(unsigned bit=0;bit<8;bit++)
            crc=(crc>>1)^((0u-(crc&1u))&0xedb88320u);
    }
    return ~crc;
}
static inline bool dm_display_encode(dm_display_preferences_t p,
                                    uint8_t out[DM_DISPLAY_RECORD_BYTES])
{
    dm_display_preferences_t validated;
    if(!out || !dm_display_preferences_set(&validated,p.day_percent,p.night_percent,p.timeout_seconds))
        return false;
    out[0]='D'; out[1]='S'; out[2]='P'; out[3]=1;
    out[4]=p.day_percent; out[5]=p.night_percent; out[6]=p.timeout_seconds; out[7]=0;
    uint32_t crc=dm_display_crc(out);
    for(unsigned i=0;i<4;i++) out[8+i]=(uint8_t)(crc>>(8*i));
    return true;
}
static inline bool dm_display_decode(const uint8_t in[DM_DISPLAY_RECORD_BYTES],
                                    dm_display_preferences_t *out)
{
    if(!out) return false;
    *out=(dm_display_preferences_t){50,20,15};
    if(!in || in[0]!='D' || in[1]!='S' || in[2]!='P' || in[3]!=1 || in[7]!=0)
        return false;
    uint32_t crc=0;
    for(unsigned i=0;i<4;i++) crc|=(uint32_t)in[8+i]<<(8*i);
    if(crc!=dm_display_crc(in)) return false;
    return dm_display_preferences_set(out,in[4],in[5],in[6]);
}
/* Reject truncated or extended serialized records before reading bytes. */
static inline bool dm_display_decode_sized(const uint8_t *in, size_t size,
                                          dm_display_preferences_t *out)
{
    if (size != DM_DISPLAY_RECORD_BYTES) return dm_display_decode(NULL, out);
    return dm_display_decode(in, out);
}
#endif
