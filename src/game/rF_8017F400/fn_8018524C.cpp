/* fn_8018524C: the bonus experience of a chapter, every frame: counts the amounts up, one after the other. */
#include "game/rF_8017F400/u_801846D0.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036BC00) */
extern "C" {
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
extern Pad* lbl_804CB5B8;
extern BonusTally* fn_8008D750(void);
extern int fn_8008DB58(BonusTally*);
extern int fn_8008DC34(BonusTally*);
extern void fn_80083B78(void*);
extern void fn_80253EE4(const char*, f32);
void fn_8018524C(ArchieveProc* p) {
    /* Frames since the last sound, 0..3. Only used here; a local static does not alias the stores through p. */
    static int lbl_804CB910;
    BonusTally* d = fn_8008D750();
    u32 held = lbl_804CB5B8->v48();
    switch (p->state) {
    case 0:
        p->state = 1;
        p->timer = 0;
        lbl_804CB910 = 0;
        break;
    case 1: case 2: case 3: case 4: case 5:
        if (d->count == 0) { p->state = 6; p->timer = 0; break; }
        if ((held & 0x400) || (held & 0x800)) {
            int i;
            for (i = 0; i < d->count; i++) p->shown[i] = d->amount[i];
            p->sum = fn_8008DB58(d);
            p->total = fn_8008DC34(d);
            p->state = 6;
            break;
        }
        {
        int k = p->state - 1;
        if (p->shown[k] >= d->amount[k]) {
            p->shown[k] = d->amount[k];
            p->timer++;
            if (p->timer >= 10) {
                if (k < d->count - 1) { p->state++; p->timer = 0; lbl_804CB910 = 0; }
                else { p->state = 6; p->timer = 0; }
            }
            break;
        }
        p->shown[k] += p->step[k];
        if (p->shown[k] > d->amount[k]) p->shown[k] = d->amount[k];
        p->sum += p->step[k];
        if (p->sum > fn_8008DB58(d)) p->sum = fn_8008DB58(d);
        p->total += p->step[k];
        if (p->total > fn_8008DC34(d)) p->total = fn_8008DC34(d);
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
