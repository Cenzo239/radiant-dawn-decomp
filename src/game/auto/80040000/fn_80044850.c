#include "game/auto/m2c_prelude.h"
#include "game/rT_80026898/u_80042AE8.h"
#pragma use_lmw_stmw on
s32 fn_8023F9F4(const char*);
s32 fn_8027D6C4();
void fn_800763E0(const char*);
void fn_80092BF8();
void fn_8023F4EC(const char*);
void fn_802525A0(int, f32);
void fn_802573EC();
void fn_80044850(void) {
    if ((u32)fn_8023F9F4("zmap/always/dispos_c.bin") != 0x40000U) {
        fn_800763E0("zmap/always/dispos_c.bin");
    }
    fn_80092BF8();
    fn_8023F4EC("zmap/common.cmp");
    if (fn_8027D6C4() == 0) {
        fn_802525A0(3, 1000.0f);
    }
    fn_802573EC();
}
