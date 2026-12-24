#include "game/rC2_8005259C/more.h"
#include "game/rC2_8005259C/u_80057D44.h"
#include "game/rC2_8005259C/u_80057D44_str.h"
#pragma use_lmw_stmw on

extern "C" void fn_80059134(void* p) {
    if (!lbl_804CB818) fn_8012FCB0();
    fn_801856F4();
    LAZY1(lbl_804CB490, lbl_804CB494, lbl_8037EE70);
    LAZY1(lbl_804CB498, lbl_804CB49C, lbl_8037EE18);
    LAZY1(lbl_804CB4A0, lbl_804CB4A4, lbl_8037EC60);
    LAZY1(lbl_804CB4A8, lbl_804CB4AC, lbl_8037EB58);
    LAZY1(lbl_804CB4B0, lbl_804CB4B8, lbl_8037EB00);
    LAZY1(lbl_804CB4C0, lbl_804CB4C4, lbl_8037EAA8);
    LAZY2(lbl_804CB4C8, lbl_804CB4D0, lbl_8037E198, lbl_8037F294);
    fn_800453B4(&lbl_803CA870, 0);
    fn_800D5448(&lbl_804CB4D0, p, 0);
    SALLY_TAIL(p);
}

extern "C" void fn_800592F0(void* p) {
    if (!lbl_804CB818) fn_8012FCB0();
    fn_801856F4();
    LAZY1(lbl_804CB460, lbl_804CB464, lbl_8037EDC0);
    LAZY1(lbl_804CB468, lbl_804CB46C, lbl_8037ED68);
    LAZY1(lbl_804CB470, lbl_804CB474, lbl_8037ED10);
    LAZY1(lbl_804CB478, lbl_804CB47C, lbl_8037ECB8);
    LAZY2(lbl_804CB480, lbl_804CB488, lbl_8037E184, lbl_8037F200);
    fn_800453B4(&lbl_803CA870, 0);
    fn_800D5448(&lbl_804CB488, p, 0);
    SALLY_TAIL(p);
}
