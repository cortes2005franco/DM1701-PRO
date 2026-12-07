#ifndef DM_PTT_STATUS_H
#define DM_PTT_STATUS_H
#include <stdbool.h>

/* Presentation model only. It must never be used as proof of RF inhibition.
 * No GPIO, radio drivers, transmission controls or key interception. */
typedef enum {
    DM_PTT_UNVERIFIED,
    DM_PTT_LOCK_REQUESTED,
    DM_PTT_LOCK_DEMO
} dm_ptt_status_t;

static inline dm_ptt_status_t dm_ptt_display_status(bool lock_requested,
                                                    bool demonstration)
{
    if (!lock_requested) return DM_PTT_UNVERIFIED;
    return demonstration ? DM_PTT_LOCK_DEMO : DM_PTT_LOCK_REQUESTED;
}

static inline const char *dm_ptt_status_es(dm_ptt_status_t state)
{
    switch (state) {
        case DM_PTT_LOCK_REQUESTED: return "Bloqueo solicitado";
        case DM_PTT_LOCK_DEMO: return "Bloqueo simulado";
        default: return "PTT sin verificar";
    }
}
#endif
