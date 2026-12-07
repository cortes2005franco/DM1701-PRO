#include "settings.h"
#include "display_preferences.h"
#include "display_menu.h"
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
static void check_menu(void) {
    dm_display_menu_t m;
    dm_display_menu_open(&m,(dm_display_preferences_t){100,1,10});
    assert(m.open && !m.editing && m.row==DM_UI_DAY);
    dm_display_menu_event(&m,DM_UI_OK);
    dm_display_menu_event(&m,DM_UI_UP); assert(m.draft.day_percent==100);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.draft.day_percent==99);
    dm_display_menu_event(&m,DM_UI_BACK); assert(m.saved.day_percent==100&&!m.editing);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.row==DM_UI_NIGHT);
    dm_display_menu_event(&m,DM_UI_OK);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.draft.night_percent==1);
    dm_display_menu_event(&m,DM_UI_UP);
    dm_display_menu_event(&m,DM_UI_OK); assert(m.saved.night_percent==2);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.row==DM_UI_TIMEOUT);
    dm_display_menu_event(&m,DM_UI_OK);
    dm_display_menu_event(&m,DM_UI_UP); assert(m.draft.timeout_seconds==15);
    dm_display_menu_event(&m,DM_UI_UP); assert(m.draft.timeout_seconds==30);
    dm_display_menu_event(&m,DM_UI_UP); assert(m.draft.timeout_seconds==30);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.draft.timeout_seconds==15);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.draft.timeout_seconds==5);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.draft.timeout_seconds==0);
    dm_display_menu_event(&m,DM_UI_DOWN); assert(m.draft.timeout_seconds==0);
    dm_display_menu_event(&m,DM_UI_OK); assert(m.saved.timeout_seconds==0);
    dm_display_menu_event(&m,DM_UI_BACK); assert(!m.open);
    dm_display_menu_event(&m,DM_UI_OK); assert(!m.open);
    dm_display_menu_open(&m,(dm_display_preferences_t){0,0,255});
    assert(m.saved.day_percent==50 && m.saved.night_percent==20 && m.saved.timeout_seconds==15);
    puts("Display menu navigation checks passed");
}
int main(void){
    check_menu();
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
