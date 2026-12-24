#include "game/rF_8017F400/types.h"

#pragma use_lmw_stmw on

extern "C" {
extern s16 fn_80123288(void*);
extern s16 fn_80123318(void*);
extern s16 fn_801233A8(void*);
extern s16 fn_80123438(void*);
extern s16 fn_801234C8(void*);
extern s16 fn_80123558(void*);
extern s16 fn_801235E8(void*);
extern s16 fn_80123678(void*);

static inline BOOL sameStats(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                             s8 b0, s8 b1, s8 b2, s8 b3, s8 b4, s8 b5, s8 b6, s8 b7) {
    if (a0 != b0) return FALSE;
    if (a1 != b1) return FALSE;
    if (a2 != b2) return FALSE;
    if (a4 != b4) return FALSE;
    if (a3 != b3) return FALSE;
    if (a5 != b5) return FALSE;
    if (a6 != b6) return FALSE;
    return a7 == b7;
}

/* Would the item's stat bonuses change any stat of the unit, after the caps? Proposed name: itemRaisesStats */
BOOL fn_801C7110(u8* u, u8* it) {
    s8 a0, a1, a2, a3, a4, a5, a6, a7;
    int b7, b6, b5, b4, b3, b2, b1, b0;
    a0 = (s8)u[0x119];
    a1 = (s8)u[0x11A];
    a2 = (s8)u[0x11B];
    a3 = (s8)u[0x11C];
    a4 = (s8)u[0x11D];
    a5 = (s8)u[0x11E];
    a6 = (s8)u[0x11F];
    a7 = (s8)u[0x120];
    b0 = a0 + it[0x22];
    b1 = a1 + it[0x23];
    b2 = a2 + it[0x24];
    b3 = a3 + it[0x25];
    b4 = a4 + it[0x26];
    b5 = a5 + it[0x27];
    b6 = a6 + it[0x28];
    b7 = a7 + it[0x29];
    if ((s8)b0 > fn_80123288(u)) b0 = (s8)fn_80123288(u);
    if ((s8)b1 > fn_80123318(u)) b1 = (s8)fn_80123318(u);
    if ((s8)b2 > fn_801233A8(u)) b2 = (s8)fn_801233A8(u);
    if ((s8)b3 > fn_80123438(u)) b3 = (s8)fn_80123438(u);
    if ((s8)b4 > fn_801234C8(u)) b4 = (s8)fn_801234C8(u);
    if ((s8)b5 > fn_80123558(u)) b5 = (s8)fn_80123558(u);
    if ((s8)b6 > fn_801235E8(u)) b6 = (s8)fn_801235E8(u);
    if ((s8)b7 > fn_80123678(u)) b7 = (s8)fn_80123678(u);
    return !sameStats(a0, a1, a2, a3, a4, a5, a6, a7, b0, b1, b2, b3, b4, b5, b6, b7);
}
}
