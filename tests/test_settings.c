#include "settings.h"
#include "display_preferences.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void defaults(const dm_settings_t *s){assert(s->brightness==50&&s->timeout_s==15&&s->spanish);}
static unsigned check_display(void) {
    dm_display_preferences_t p={50,20,15};
    unsigned count=0;
    assert(!dm_display_preferences_set(NULL,50,20,15)); count++;
    for(int day=0;day<=101;day++) for(int night=0;night<=101;night++) {
        for(int timeout=-1;timeout<=31;timeout++) {
            dm_display_preferences_t old=p;
            bool expected=day>=1&&day<=100&&night>=1&&night<=100&&
                          timeout>=0&&timeout<=30&&timeout%5==0;
            assert(dm_display_preferences_set(&p,day,night,timeout)==expected);
            if(expected) {
                assert(p.day_percent==day&&p.night_percent==night&&p.timeout_seconds==timeout);
            } else {
                assert(p.day_percent==old.day_percent&&p.night_percent==old.night_percent&&p.timeout_seconds==old.timeout_seconds);
            }
            count++;
        }
    }
    return count;
}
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
    printf("%u casos de pantalla correctos.\n",check_display());
    printf("%u casos correctos; 0 fallos. Pruebas de configuracion en PC.\n",checks);
}
