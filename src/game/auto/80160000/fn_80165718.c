#include "game/auto/m2c_prelude.h"
#pragma pool_strings on
#pragma readonly_strings on /* the TU's strings are one pool in .rodata (lbl_8036B0D0) */
#if TARGET_PC
FE10_PROTO void fn_8023F1A0(char *, int);
#else
M2C_UNK fn_8023F1A0();
#endif

void fn_80165718(void) {
    fn_8023F1A0("cp/cp_data.cms", 0xC20);
}
