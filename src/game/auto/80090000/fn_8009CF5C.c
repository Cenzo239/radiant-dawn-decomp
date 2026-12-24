#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_8023F1A0(char *, int);
#else
M2C_UNK fn_8023F1A0();
#endif
/* first string of the pool of the original file, lbl_80364A70 (rD_8008E3B4/fn_8009CF6C.cpp has the rest) */
#pragma pool_strings on
#pragma readonly_strings on

void fn_8009CF5C(void) {
    fn_8023F1A0("scripts/startup.cmb", 0xC00);
}
