#include "settings.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void defaults(const dm_settings_t *s){assert(s->brightness==50&&s->timeout_s==15&&s->spanish);}
int main(void){
    uint8_t raw[DM_SETTINGS_BYTES],copy[DM_SETTINGS_BYTES];
    dm_settings_t s={77,30,false},out;
    unsigned checks=0;
    assert(dm_settings_encode(&s,raw));assert(dm_settings_decode(raw,&out));
    assert(out.brightness==77&&out.timeout_s==30&&!out.spanish);checks++;
    for(unsigned i=0;i<DM_SETTINGS_BYTES;i++)for(unsigned bit=0;bit<8;bit++){
        memcpy(copy,raw,sizeof copy);copy[i]^=(uint8_t)(1u<<bit);
        assert(!dm_settings_decode(copy,&out));defaults(&out);checks++;
    }
    memset(copy,0,sizeof copy);assert(!dm_settings_decode(copy,&out));defaults(&out);checks++;
    memset(copy,255,sizeof copy);assert(!dm_settings_decode(copy,&out));defaults(&out);checks++;
    assert(!dm_settings_decode(NULL,&out));defaults(&out);checks++;
    assert(!dm_settings_decode(raw,NULL));checks++;
    assert(!dm_settings_encode(NULL,raw));checks++;
    assert(!dm_settings_encode(&s,NULL));checks++;
    s.brightness=101;assert(!dm_settings_encode(&s,raw));checks++;
    s.brightness=100;s.timeout_s=4;assert(!dm_settings_encode(&s,raw));checks++;
    s.timeout_s=121;assert(!dm_settings_encode(&s,raw));checks++;
    s.timeout_s=120;assert(dm_settings_encode(&s,raw));assert(dm_settings_decode(raw,&out));assert(out.timeout_s==120&&out.brightness==100);checks++;
    printf("%u casos correctos; 0 fallos. Pruebas de configuracion en PC.\n",checks);
}
