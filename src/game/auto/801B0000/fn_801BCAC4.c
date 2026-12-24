#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_800E24F8(char *);
#else
M2C_UNK fn_800E24F8();
#endif
#pragma pool_strings on
#pragma readonly_strings on

void fn_801BCAC4(void) {
    fn_800E24F8("EID_FLAG1");
    fn_800E24F8("EID_ARROW1");
    fn_800E24F8("EID_BIORHYTHM_P");
}
