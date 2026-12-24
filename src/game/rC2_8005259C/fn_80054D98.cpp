#include "game/rC2_8005259C/more.h"
#include "game/rC2_8005259C/u_80053E7C.h"
#pragma use_lmw_stmw on

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037DE20[];
#else
extern "C" void fn_80054D20(void* proc);
#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the string pool */
#pragma readonly_strings on
/* E_RoundCond: a status condition ends (list made by fn_80054D98) */
void* lbl_8037DE20[17] = {
    (void*)0x2003, (void*)"E_RoundCond",
    (void*)0x100A,
    (void*)0x1001, /* 0: one unit */
    (void*)0x200F, (void*)fn_80053E7C,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80054D20,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80054B7C,
    (void*)0x200F, (void*)fn_80053F34,
    (void*)0x100C,
    (void*)0x631001,
    0,
};
#pragma pop
#endif

extern "C" int fn_80054D98(void* parent, u8 n) {
    u8 buf[24];
    int i;
    fn_800CFB34(&lbl_803E7320);
    fn_8010E41C(buf, 0);
    for (i = 1; i <= 0xfe; i++) {
        UFull* u = GetU(i);
        if (u->ec == 0) continue;
        if (!buf[u->f4->b8]) continue;
        if (!fn_80108D00(u->sk, n) || (u->flags & 0x10000dc)) {
            fn_80108E20(u->sk, n);
        } else {
            fn_800CFC50(&lbl_803E7320, u->x, u->y, u->fc, n);
        }
    }
    if (lbl_803E7320.i0 == 0) {
        return 0;
    }
    fn_80081194(lbl_8037DE20, parent);
    return 1;
}
