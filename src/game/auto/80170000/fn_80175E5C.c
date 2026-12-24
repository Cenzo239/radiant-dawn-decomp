#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_80175E7C.h"

/* A number for a screen filter: fn_800AA1E4 stores it in the filter's +0x3C and fn_8017C2B0 finds the filter by it. */
u16 fn_80175E5C(void) {
    u16 temp_r3;

    temp_r3 = lbl_804CB8C8 + 0x8000;
    lbl_804CB8C8 = (lbl_804CB8C8 + 1) & 0x7FFF;
    return temp_r3;
}
