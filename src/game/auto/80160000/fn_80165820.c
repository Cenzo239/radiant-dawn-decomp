#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the TU's strings are one pool in .rodata (lbl_8036B0D0) */
#if TARGET_PC
FE10_PROTO int * fn_80078CCC(int, ...);
FE10_PROTO int fn_801148D8(void *, unsigned int);
#else
s32 fn_80078CCC();
s32 fn_801148D8();
#endif
M2C_UNK fn_80170F50();
M2C_UNK memset();
/* the battle map and the AI state; their members are in rQ_80163178/types.h (C++) */
struct Map;
struct AiCfg;
extern struct Map lbl_803EC898;
extern struct AiCfg lbl_804183F0;
extern s32 lbl_804CB8C4;

/* Pool order for this file on its own, never called: the TU's pool starts with the path that fn_80165718 and
 * fn_80165728 use, so "" sits at +0xF. The merged unit gets it from them and leaves this out. */
void pool_80165820(const char **p) {
    p[0] = "cp/cp_data.cms";
}

void fn_80165820(void) {
    M2C_FIELD(&lbl_804183F0, s32 *, 8) = 0xFFFF;
    M2C_FIELD(&lbl_804183F0, s8 *, 0xC) = 2;
    fn_80170F50(0xFFFF);
    memset((s8 *) &lbl_804183F0 + 0x10, 0, 0x14);
    lbl_804CB8C4 = fn_80078CCC(fn_801148D8(&lbl_803EC898, 6), "", 0);
}
