#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
u64 OSGetTime();
/* Start mark of a timing (script command 0x210D passes its name). lbl_804CB710 is defined in rK_800CF8BC/fn_800CD5F4.cpp. */
#if TARGET_PC /* two objects in the dtk split */
extern u32 lbl_804CB710;
extern u32 lbl_804CB714;
#else
extern u64 lbl_804CB710;
#endif
void fn_800CDF54(void) {
#if TARGET_PC
    u64 t = OSGetTime();
    lbl_804CB714 = (u32) t;
    lbl_804CB710 = t >> 32;
#else
    lbl_804CB710 = OSGetTime();
#endif
}
