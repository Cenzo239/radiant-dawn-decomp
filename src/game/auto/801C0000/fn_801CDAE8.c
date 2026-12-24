#include "game/auto/m2c_prelude.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036EA00) */
#if TARGET_PC
FE10_PROTO void fn_800E24F8(char *);
#else
M2C_UNK fn_800E24F8();
#endif
/* Scaffolding, not game code: the pool offset of the string of fn_801CD994, which comes first. */
#pragma push
#pragma force_active off
void StringPool_801CDAE8(const char** p) {
    p[0] = "r_hand";
}
#pragma pop

void fn_801CDAE8(void) {
    fn_800E24F8("EID_HANDPOWDER");
}
