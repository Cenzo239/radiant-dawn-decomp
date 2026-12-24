#include "game/rF_8017F400/types.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036BC00) */
extern "C" {
/* Scaffolding, not game code: the original file's earlier functions put these strings first in the pool. */
#pragma push
#pragma force_active off
void StringPool_8018524C(const char** p) {
    p[0] = "%6d";
    p[1] = "MS_ACH_GOUKEI";
    p[2] = "P";
    p[3] = "window/achieve/achieve";
    p[4] = ".cms";
}
#pragma pop
typedef struct BD { u8 pad[0x100]; int x100[9]; int n; } BD;
typedef struct BP { u8 pad[0x30]; int st; int t; int cur[5]; int x4c; int x50; s16 inc[1]; } BP;
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
extern Pad* lbl_804CB5B8;
extern BD* fn_8008D750(void);
extern int fn_8008DB58(BD*);
extern int fn_8008DC34(BD*);
extern void fn_80083B78(void*);
extern void fn_80253EE4(const char*, f32);
void fn_8018524C(BP* p) {
    /* Only used here; a local static does not alias the stores through p. */
    static int lbl_804CB910;
    BD* d = fn_8008D750();
    u32 held = lbl_804CB5B8->v48();
    switch (p->st) {
    case 0:
        p->st = 1;
        p->t = 0;
        lbl_804CB910 = 0;
        break;
    case 1: case 2: case 3: case 4: case 5:
        if (d->n == 0) { p->st = 6; p->t = 0; break; }
        if ((held & 0x400) || (held & 0x800)) {
            int i;
            for (i = 0; i < d->n; i++) p->cur[i] = d->x100[i];
            p->x4c = fn_8008DB58(d);
            p->x50 = fn_8008DC34(d);
            p->st = 6;
            break;
        }
        {
        int k = p->st - 1;
        if (p->cur[k] >= d->x100[k]) {
            p->cur[k] = d->x100[k];
            p->t++;
            if (p->t >= 10) {
                if (k < d->n - 1) { p->st++; p->t = 0; lbl_804CB910 = 0; }
                else { p->st = 6; p->t = 0; }
            }
            break;
        }
        p->cur[k] += p->inc[k];
        if (p->cur[k] > d->x100[k]) p->cur[k] = d->x100[k];
        p->x4c += p->inc[k];
        if (p->x4c > fn_8008DB58(d)) p->x4c = fn_8008DB58(d);
        p->x50 += p->inc[k];
        if (p->x50 > fn_8008DC34(d)) p->x50 = fn_8008DC34(d);
        if (lbl_804CB910 == 0) fn_80253EE4("SFX_SYS_EVT_EXP_UP1", 0.0f);
        lbl_804CB910 = (lbl_804CB910 + 1) % 4;
        }
        break;
    case 6:
        if ((held & 0x400) || (held & 0x800)) fn_80083B78(p);
        break;
    }
}
}
