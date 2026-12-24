#include "game/rC2_8005259C/decls.h"
#include "game/rC2_8005259C/u_80057D44.h"
#pragma use_lmw_stmw on

extern "C" int fn_8005FBE0(void* a, Menu* m) {
    MenuProc* p;
    if (fn_801A2224(lbl_8041EB20)) {
        return 0x40;
    }
    lbl_804CB550 = 0x8c;
    p = m->proc;
    LAZY1(lbl_804CB490, lbl_804CB494, lbl_8037EE70);
    LAZY1(lbl_804CB498, lbl_804CB49C, lbl_8037EE18);
    LAZY1(lbl_804CB4A0, lbl_804CB4A4, lbl_8037EC60);
    LAZY1(lbl_804CB4A8, lbl_804CB4AC, lbl_8037EB58);
    LAZY1(lbl_804CB4B0, lbl_804CB4B8, lbl_8037EB00);
    LAZY1(lbl_804CB4C0, lbl_804CB4C4, lbl_8037EAA8);
    LAZY2(lbl_804CB4C8, lbl_804CB4D0, lbl_8037E198, lbl_8037F294);
    fn_800453B4(&lbl_803CA870, 0);
    fn_800D5448(&lbl_804CB4D0, p, 0);
    return 9;
}
