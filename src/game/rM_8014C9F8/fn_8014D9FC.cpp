/* fn_8014D9FC: starts the snow process. Sets the default speeds and alphas, then fills the whole screen with
 * flake processes (three flakes each) until the process pool is half full.
 * SpawnAll is an inline of its own (it owns p and i); InitFlake (u_8014D370.h) is shared with fn_8014D808. */
#include "game/rM_8014C9F8/u_8014D370.h"

extern "C" {

void fn_8014D7F0(void);
void fn_8014D800(void);
void fn_8014D808(Snow* s);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80386CD0[];
extern u8 lbl_80386CE0[];
#else
extern void* lbl_80386CD0[];
/* script of the snow process: name, free the texture at the end, load it, spawn every frame. Its short name
   string is .sdata2 (lbl_804CE1B8), between the literals of fn_8014D370 and those of fn_8014D9FC. */
#pragma push
#pragma readonly_strings on
void* lbl_80386CE0[] = {(void*)0x2003, (void*)"E_S2D", (void*)0x2004, (void*)fn_8014D800, (void*)0x200F,
                        (void*)fn_8014D7F0, (void*)0x201A, (void*)fn_8014D808, 0};
#pragma pop
#endif

}

static inline void SpawnAll(Snow* s) {
    FlakeProc* p = (FlakeProc*)fn_80081050(lbl_80386CD0, s);
    for (int i = 0; i < 3; i++) {
        p->f[i].x = fn_80089ED0() % 0x25F0000;
        p->f[i].y = fn_80089ED0() % 0x1F40000 - 0xC80000;
        InitFlake(p, i, s->tint);
    }
}

extern "C" {

void fn_8014D9FC(void* parent, u8* tint) {
    Snow* s = (Snow*)fn_80081050(lbl_80386CE0, parent);
    if (s != NULL) {
        lbl_804CB890 = 0x4000;
        lbl_804CB898 = 0x2000;
        lbl_804CB894 = 0xC000;
        lbl_804CB89C = 0x1000;
        lbl_804CB8A0 = 0x28;
        lbl_804CB8A1 = 0x80;
        s->rate = 0.2f;
        s->acc = 0.0f;
        s->tint = tint;
        while (1) {
            if (0x80 - fn_800839DC() < 1) {
                return;
            }
            SpawnAll(s);
        }
    }
}

}
