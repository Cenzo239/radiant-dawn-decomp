#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
/* unit info screen: the new unit slides in after a change of unit (the slide out is fn_801C6830) */
typedef struct UInfoData {
    u8 pad[8];
    s16 t;      /* 0x08 */
    u8 pad0A[6];
    s32 dir;    /* 0x10 */
    u8 pad14[4];
    f32 x18, x1C;
    u8 pad20[4];
    f32 x, y;   /* 0x24 */
} UInfoData;
typedef struct UInfoProc { u8 pad[0x30]; UInfoData *d; } UInfoProc;

void fn_80083B78(void *);
f32 fn_8017F68C(int a, f32 x, f32 y, f32 t, f32 d);

void fn_801C6C30(UInfoProc *p) {
    UInfoData *d = p->d;
    d->t--;
    if (d->dir == 1) {
        d->x1C = fn_8017F68C(4, 100.0f, 0.0f, 7 - d->t, 7.0f);
        d->y = 170.0f;
    } else {
        d->x1C = fn_8017F68C(4, -100.0f, 0.0f, 7 - d->t, 7.0f);
        d->y = 170.0f;
    }
    d->x18 = 0.0f;
    d->x = 16.0f;
    if (d->t <= 0) {
        fn_80083B78(p);
    }
}
