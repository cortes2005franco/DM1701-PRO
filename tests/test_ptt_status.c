#include "ptt_status.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>

int main(void)
{
    assert(dm_ptt_display_status(false,false)==DM_PTT_UNVERIFIED);
    assert(dm_ptt_display_status(false,true)==DM_PTT_UNVERIFIED);
    assert(dm_ptt_display_status(true,false)==DM_PTT_LOCK_REQUESTED);
    assert(dm_ptt_display_status(true,true)==DM_PTT_LOCK_DEMO);
    assert(strcmp(dm_ptt_status_es(DM_PTT_UNVERIFIED),"PTT sin verificar")==0);
    assert(strcmp(dm_ptt_status_es(DM_PTT_LOCK_REQUESTED),"Bloqueo solicitado")==0);
    assert(strcmp(dm_ptt_status_es(DM_PTT_LOCK_DEMO),"Bloqueo simulado")==0);
    assert(strcmp(dm_ptt_status_es((dm_ptt_status_t)99),"PTT sin verificar")==0);
    puts("8 PTT status presentation checks passed; no physical inhibition tested.");
    return 0;
}
