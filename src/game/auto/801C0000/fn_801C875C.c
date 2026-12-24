#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * fn_8010B228(char *);
#else
u32 fn_8010B228();
#endif
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036E6D8) */

s32 fn_801C875C(u32 arg0) {
    u32 temp_r3;

    if (arg0 == fn_8010B228("IID_LIVE")) {
        return 5;
    }
    if (arg0 == fn_8010B228("IID_RELIVE")) {
        return 0xF;
    }
    if (arg0 == fn_8010B228("IID_RECOVER")) {
        return 0x19;
    }
    if (arg0 == fn_8010B228("IID_REBLOW")) {
        return 0x14;
    }
    if (arg0 == fn_8010B228("IID_RESERVE")) {
        return 0x1E;
    }
    if (arg0 == fn_8010B228("IID_GODDESSROD")) {
        return 0x1E;
    }
    if (arg0 == fn_8010B228("IID_REWARP")) {
        return 0x14;
    }
    temp_r3 = fn_8010B228("IID_MATRONA");
    return ((s32) ~((arg0 - temp_r3) | (temp_r3 - arg0)) >> 0x1F) & 0x14;
}
