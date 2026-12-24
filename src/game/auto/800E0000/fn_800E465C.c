#include "game/auto/m2c_prelude.h"
#include "game/rK_800CF8BC/mueffect.h"
#if TARGET_PC
FE10_PROTO void * fn_800893E4(void *, void *(*)(void *, void *), void *);
#else
M2C_UNK fn_800893E4();
#endif

void fn_800E465C(
#if TARGET_PC
void *arg0, void *arg1
#else
s32 arg0, s32 arg1
#endif
) {
    fn_800893E4(lbl_80384278, arg0, arg1);
}
