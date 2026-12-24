#include "game/auto/m2c_prelude.h"
#include "game/rE_800E5DE4/mapstr.h"
#if TARGET_PC
FE10_PROTO void fn_800F6604(void *, char *);
#else
M2C_UNK fn_800F6604();
#endif

void fn_80102620(s8 *arg0) {
    fn_800F6604(M2C_FIELD(arg0, s32 *, 0x30), STR_DEATH);
}
