#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * fn_8010B228(char *);
#else
u32 fn_8010B228();
#endif
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036E6D8) */

/* Scaffolding, not game code: the strings of fn_801C875C, which come first in the pool. */
#pragma push
#pragma force_active off
void StringPool_801C8858(const char **p) {
    p[0] = "IID_LIVE";
    p[1] = "IID_RELIVE";
    p[2] = "IID_RECOVER";
    p[3] = "IID_REBLOW";
    p[4] = "IID_RESERVE";
    p[5] = "IID_GODDESSROD";
    p[6] = "IID_REWARP";
    p[7] = "IID_MATRONA";
}
#pragma pop

s32 fn_801C8858(
#if TARGET_PC
void *arg0
#else
u32 arg0
#endif
) {
#if TARGET_PC
    void *temp_r3;
#else
    u32 temp_r3;
#endif

    if (arg0 == fn_8010B228("IID_HERB")) {
        return 0xA;
    }
    if (arg0 == fn_8010B228("IID_VULNERARY")) {
        return 0x14;
    }
    if (arg0 == fn_8010B228("IID_CONCOCTION")) {
        return 0x28;
    }
    if (arg0 == fn_8010B228("IID_ELIXIR")) {
        return 0x78;
    }
    if (arg0 == fn_8010B228("IID_LIVE")) {
        return 0xA;
    }
    if (arg0 == fn_8010B228("IID_RELIVE")) {
        return 0x14;
    }
    if (arg0 == fn_8010B228("IID_RECOVER")) {
        return 0x78;
    }
    if (arg0 == fn_8010B228("IID_REBLOW")) {
        return 0xA;
    }
    if (arg0 == fn_8010B228("IID_RESERVE")) {
        return 0xA;
    }
    if (arg0 == fn_8010B228("IID_GODDESSROD")) {
        return 0x78;
    }
    if (arg0 == fn_8010B228("IID_MATRONA")) {
        return 0x78;
    }
    temp_r3 = fn_8010B228("IID_OLIVI");
#if TARGET_PC
    return arg0 == temp_r3 ? 0xF : 0;
#else
    return ((s32) ~((arg0 - temp_r3) | (temp_r3 - arg0)) >> 0x1F) & 0xF;
#endif
}
