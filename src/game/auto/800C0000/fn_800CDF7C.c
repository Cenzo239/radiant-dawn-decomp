#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
u64 OSGetTime();
/* End mark of a timing (script command 0x210E passes its name). */
#if TARGET_PC /* two objects in the dtk split */
extern s32 lbl_804CB710; extern u32 lbl_804CB714;
#else
extern u64 lbl_804CB710;
#endif
void fn_800CDF7C(void) {
#if TARGET_PC
    u64 t = OSGetTime(); lbl_804CB714 = (u32)t; lbl_804CB710 = (u32)(t>>32);
#else
    lbl_804CB710 = OSGetTime();
#endif
}
