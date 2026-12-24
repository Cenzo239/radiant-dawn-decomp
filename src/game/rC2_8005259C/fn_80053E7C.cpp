/* First step of a round in the scripts of this file (E_RoundBeast, E_RoundHP, ...): centres the camera on the current
 * unit of the list lbl_803E7320, or jumps to the script's end, label 0x63, after the last one. */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void fn_80053E7C(void* p) {
    Word* w = fn_800CFD3C(&lbl_803E7320);
    if (w == 0) {
        fn_80083DC4(p, 0x63);
    } else {
        Unit2* u = (Unit2*)fn_800CFB0C(w);
        if (u && !((u32)u->flags108 & 0x10000dc)) {
            fn_800620A8(&lbl_803CAB38, u->x102, u->y103);
        }
    }
}
