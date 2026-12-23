/* fn_8014D808: snow process step. Spends the accumulated amount on new flake processes (three flakes each,
 * entering from the top edge) until it drops below zero or the process pool is nearly full.
 * SpawnTop is an inline of its own (it owns p and i); InitFlake (u_8014D370.h) is shared with fn_8014D9FC. */
#include "game/rM_8014C9F8/u_8014D370.h"

extern "C" {

void fn_8014D370(FlakeProc* p);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80386CD0[];
#else
/* script of a flake process: draw every frame */
void* lbl_80386CD0[] = {(void*)0x1027, (void*)0x201A, (void*)fn_8014D370, 0};
#endif

}

static inline void SpawnTop(Snow* s) {
    FlakeProc* p = (FlakeProc*)fn_80081050(lbl_80386CD0, s);
    for (int i = 0; i < 3; i++) {
        p->f[i].x = fn_80089ED0() % 0x2600000;
        p->f[i].y = -(fn_80089ED0() & 0x3FFFFF);
        InitFlake(p, i, s->tint);
    }
}

extern "C" {

void fn_8014D808(Snow* s) {
    while (1) {
        if (s->acc < 0.0f) {
            s->acc += s->rate;
            return;
        }
        if (0x100 - fn_800839DC() < 1) {
            return;
        }
        SpawnTop(s);
        s->acc -= 1.0f;
    }
}

}
