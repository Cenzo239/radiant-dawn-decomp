/* fn_801520C0: starts the dissolve that lets the text of a talk window appear (struct Dissolve): an empty mask and its
   texels in random order. Both loops are inlines with their own counters (that fixes the counter/offset registers). */
#include "game/rM_8014C9F8/u_80150AC0.h"
#pragma auto_inline off

extern "C" {

extern void* fn_800791B0(int);
extern int fn_80089C88(int); /* random number below n */
extern void fn_80151F4C(Dissolve* d);
extern void fn_80152080(Dissolve* d);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80386E8C[];
#else
/* free the mask at the end, show 8 texels a frame */
void* lbl_80386E8C[] = {(void*)0x2004, (void*)fn_80152080, (void*)0x201A, (void*)fn_80151F4C, 0};
#endif

static inline void Init(Dissolve* d) {
    int i;
    for (i = 0; i < 0x200; i++) {
        d->order[i] = i;
        d->tex[i] = 0;
    }
}
static inline void Shuf(Dissolve* d) {
    int i;
    for (i = 0; i < 0x200; i++) {
        int j = fn_80089C88(0x200 - i) + i;
        s16 t = d->order[i];
        d->order[i] = d->order[j];
        d->order[j] = t;
    }
}
void fn_801520C0(Win* w, void* parent) {
    if (!(lbl_804CB700.has(3))) {
        w->col.a = 0xFF;
        w->alpha = 0xFF;
        Dissolve* d = (Dissolve*)fn_80081194(lbl_80386E8C, parent);
        lbl_804CB8A8 = d;
        d->left = 0x40;
        d->pos = 0;
        d->tex = (u8*)fn_800791B0(0x200);
        d->order = (s16*)fn_800791B0(0x400);
        Init(d);
        Shuf(d);
    }
}

}
