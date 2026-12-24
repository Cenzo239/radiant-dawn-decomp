#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_80175E7C.h"
#if TARGET_PC
FE10_PROTO void * fn_80081194(void *, void *);
#else
s8 * fn_80081194();
#endif

#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_8017745C(s8 *);
void fn_80177468(u8 *);
#pragma push
#pragma pool_strings off
void *lbl_80387A78[8] = {
    (void *)0x2003, (void *)"E_FrameWaitAnyKey",
    (void *)0x100A,
    (void *)0x200F, (void *)fn_8017745C,
    (void *)0x201A, (void *)fn_80177468,
    0,
};
#pragma pop
#endif

void fn_801774DC(s32 arg0, s16 arg1) {
    M2C_FIELD(fn_80081194(lbl_80387A78, arg0), s16 *, 0x32) = arg1;
}
