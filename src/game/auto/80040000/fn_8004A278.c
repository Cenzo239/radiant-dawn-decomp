#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void fn_801039E8(void *, void *);
#else
M2C_UNK fn_801039E8();
#endif
#ifndef RT_TYPES_H /* a merged unit has the region header's declaration (CmdState) */
extern u8 lbl_803CA870[0x130];
#endif

void fn_8004A278(s32 arg0) {
    fn_801039E8(M2C_FIELD(&lbl_803CA870, s32 *, 0), arg0);
}

