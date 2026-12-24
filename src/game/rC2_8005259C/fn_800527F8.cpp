/* Two drawing steps of the player phase (script lbl_8037DB60 in fn_800539F8.cpp). */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void fn_800527F8(void) {
    if (fn_80068D74() && !(lbl_804CB700 & 0x80)) {
        fn_80131DE4();
        fn_80133034();
    }
}

extern "C" void fn_80052834(void) {
    s8 y;
    s8 x;
    fn_80131DE4();
    fn_80133034();
    y = lbl_803CAB38.f938;
    x = lbl_803CAB38.f934;
    fn_80140864(x, y);
    fn_80140880();
}
