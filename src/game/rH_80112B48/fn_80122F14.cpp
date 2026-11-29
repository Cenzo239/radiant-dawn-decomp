/* Stat limits, 80122F14 (split from fn_80121E3C.cpp: other TU). */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern void* lbl_804CA4EC;
extern int fn_8011B77C(void*, void*);

static inline s16 StatLim(Unit* u, int i) {
    int m = u->job->max[i];
    if (u->job->promoted && fn_8011B77C(u->skills, lbl_804CA4EC)) {
        m = ((Job*)u->job->promoted)->max[i];
    }
    return m - (u->person->base[i] + u->job->base[i]);
}

s16 fn_80122F14(Unit* u, u32 k) {
    switch (k) {
    case 0:
        return StatLim(u, 0);
    case 1:
        return StatLim(u, 1);
    case 2:
        return StatLim(u, 2);
    case 3:
        return StatLim(u, 3);
    case 4:
        return StatLim(u, 4);
    case 5:
        return StatLim(u, 5);
    case 6:
        return StatLim(u, 6);
    case 7:
        return StatLim(u, 7);
    }
    return -1;
}

}
