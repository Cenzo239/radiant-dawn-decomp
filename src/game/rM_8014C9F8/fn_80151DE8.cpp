/* fn_80151DE8: starts the wait after a message: t frames, scaled by byte 0x23 of the record of fn_80060728 (guessed: the
   message speed of the settings), unless the talk is being skipped.
   The two flag copies are declared `u32 f, s;`, not `u32 s, f;`. The original loads lbl_804CB878 and lbl_804CB700 twice
   each, back to back (one copy for the first test, one for the later test): extra reads through a volatile cast (VOL),
   which a port does not need. The beq/b pair after the (flags & 3) test is a switch with its default first.
   Plain source: wip/near.cpp (if (has(0x200)) return; if (has(3)) return; ...). */
#include "game/rM_8014C9F8/u_80150AC0.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_803CAB38[];
extern u32* fn_80060728(void*);
extern void fn_80151D94(Proc* p);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80386E68[];
#else
/* waits Proc.sleep frames or until the player skips the talk; the label is one no goto uses */
#pragma push
#pragma pool_strings off /* the name is an object of its own (lbl_8036A070), in front of the pool */
#pragma readonly_strings on
void* lbl_80386E68[] = {(void*)0x2003, (void*)"E_MessWaitProc", (void*)0x54911001, (void*)0x201A, (void*)fn_80151D94, 0};
#pragma pop
#endif

#define VOL(x) (*(volatile u32*)&(x))
void fn_80151DE8(void* a, void* parent, int t) {
    Proc* p;
    u32 f, s;
    s = VOL(lbl_804CB878);
    if (lbl_804CB878.has(0x200)) {
        return;
    }
    f = VOL(lbl_804CB700);
    switch (lbl_804CB700.has(3)) { default: return; case 0: break; }
    if (!(f & 0x6000) && !(s & 0x40000)) {
        if ((*fn_80060728(lbl_803CAB38) >> 27 & 3) == 3) {
            return;
        }
    }
    if (((s8*)fn_80060728(lbl_803CAB38))[0x23] != 0) {
        t = t * ((s8*)fn_80060728(lbl_803CAB38))[0x23] / 4;
        if (t == 0) {
            t = 1;
        }
    }
    p = fn_80081194(lbl_80386E68, parent);
    p->sleep = t;
}

}
