#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_80175E7C.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * fn_80081050(void *, void *);
FE10_PROTO void * fn_8008580C(void *, void *);
#else
s8 * fn_80081050();
s32 fn_8008580C();
#endif

#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_80177390(s32);
void fn_801773A8(u8 *);
#pragma push
#pragma pool_strings off
void *lbl_80387A58[7] = {
    (void *)0x2003, (void *)"E_TreeProc",
    (void *)0x2004, (void *)fn_80177390, /* ends the parents of the leaves that are left */
    (void *)0x201A, (void *)fn_801773A8,
    0,
};
#pragma pop
#endif

void
#if TARGET_PC
*
#endif
fn_801773BC(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    s8 *t;
#if TARGET_PC
    t = fn_8008580C(lbl_80387A58, arg0);
    if (t == 0) {
        t = fn_80081050(lbl_80387A58, arg0);
        M2C_FIELD(t, s32 *, 0x30) = 0;
    }
    return t;
#else
    if (fn_8008580C(lbl_80387A58, arg0) == 0) {
        t = fn_80081050(lbl_80387A58, arg0);
        M2C_FIELD(t, s32 *, 0x30) = 0;
    }
#endif
}

