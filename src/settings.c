#include "settings.h"
static uint32_t crc32(const uint8_t *p, unsigned n) {
    uint32_t c=0xffffffffu;
    for(unsigned i=0;i<n;i++) { c^=p[i]; for(unsigned j=0;j<8;j++) c=(c>>1)^((0u-(c&1u))&0xedb88320u); }
    return ~c;
}
void dm_settings_defaults(dm_settings_t *out) {
    if(out) { out->brightness=50; out->timeout_s=15; out->spanish=true; }
}
static bool valid(const dm_settings_t *s) {
    return s && s->brightness<=100 && s->timeout_s>=5 && s->timeout_s<=120;
}
bool dm_settings_encode(const dm_settings_t *s, uint8_t out[DM_SETTINGS_BYTES]) {
    if(!out || !valid(s)) return false;
    for(unsigned i=0;i<DM_SETTINGS_BYTES;i++) out[i]=0;
    out[0]='D';out[1]='M';out[2]='P';out[3]='R';out[4]=1;
    out[5]=s->brightness;out[6]=s->timeout_s;out[7]=s->spanish?1:0;
    uint32_t c=crc32(out,12);
    for(unsigned i=0;i<4;i++) out[12+i]=(uint8_t)(c>>(8*i));
    return true;
}
bool dm_settings_decode(const uint8_t in[DM_SETTINGS_BYTES], dm_settings_t *out) {
    if(!out) return false;
    dm_settings_defaults(out);
    if(!in) return false;
    uint32_t c=0;for(unsigned i=0;i<4;i++) c|=(uint32_t)in[12+i]<<(8*i);
    if(c!=crc32(in,12)||in[0]!='D'||in[1]!='M'||in[2]!='P'||in[3]!='R'||in[4]!=1||in[7]>1) return false;
    for(unsigned i=8;i<12;i++) if(in[i]!=0) return false;
    dm_settings_t candidate={in[5],in[6],in[7]!=0};
    if(!valid(&candidate)) return false;
    *out=candidate;return true;
}

bool dm_settings_decode_sized(const uint8_t *in, size_t size, dm_settings_t *out) {
    if (size != DM_SETTINGS_BYTES) return dm_settings_decode(NULL, out);
    return dm_settings_decode(in, out);
}
