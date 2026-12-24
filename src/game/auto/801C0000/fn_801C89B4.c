#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_800E6F7C(void *, void (*)(void *));
FE10_PROTO void fn_800E700C(void *, void (*)(void *));
FE10_PROTO void fn_800E709C(void *, void (*)(void *));
FE10_PROTO void fn_800E712C(void *, void (*)(void *));
FE10_PROTO void fn_800E73B0(void *, void (*)(void *));
FE10_PROTO void fn_800E73F8(void *, void (*)(void *));
FE10_PROTO void fn_800E7670(void *, void (*)(void *));
FE10_PROTO void fn_800E76B8(void *, void (*)(void *));
FE10_PROTO void fn_800E7700(void *, void (*)(void *));
FE10_PROTO void fn_800E7748(void *, void (*)(void *));
FE10_PROTO void fn_800E7898(void *, void (*)(void *));
FE10_PROTO void fn_800E78E0(void *, void (*)(void *));
FE10_PROTO void fn_800E7928(void *, void (*)(void *));
FE10_PROTO void fn_800E7970(void *, void (*)(void *));
FE10_PROTO void fn_800E79B8(void *, void (*)(void *));
FE10_PROTO void fn_800E7A00(void *, void (*)(void *));
FE10_PROTO void fn_800E7A48(void *, void (*)(void *));
FE10_PROTO void fn_800E7A90(void *, void (*)(void *));
FE10_PROTO void * fn_8010B228(char *);
#else
M2C_UNK fn_800E6F7C();
M2C_UNK fn_800E700C();
M2C_UNK fn_800E709C();
M2C_UNK fn_800E712C();
M2C_UNK fn_800E73B0();
M2C_UNK fn_800E73F8();
M2C_UNK fn_800E7670();
M2C_UNK fn_800E76B8();
M2C_UNK fn_800E7700();
M2C_UNK fn_800E7748();
M2C_UNK fn_800E7898();
M2C_UNK fn_800E78E0();
M2C_UNK fn_800E7928();
M2C_UNK fn_800E7970();
M2C_UNK fn_800E79B8();
M2C_UNK fn_800E7A00();
M2C_UNK fn_800E7A48();
M2C_UNK fn_800E7A90();
u32 fn_8010B228();
#endif
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036E6D8) */

/* Scaffolding, not game code: the strings of fn_801C875C and fn_801C8858, which come first in the pool. */
#pragma push
#pragma force_active off
void StringPool_801C89B4(const char **p) {
    p[0] = "IID_LIVE";
    p[1] = "IID_RELIVE";
    p[2] = "IID_RECOVER";
    p[3] = "IID_REBLOW";
    p[4] = "IID_RESERVE";
    p[5] = "IID_GODDESSROD";
    p[6] = "IID_REWARP";
    p[7] = "IID_MATRONA";
    p[8] = "IID_HERB";
    p[9] = "IID_VULNERARY";
    p[10] = "IID_CONCOCTION";
    p[11] = "IID_ELIXIR";
    p[12] = "IID_OLIVI";
}
#pragma pop

void fn_801C89B4(
#if TARGET_PC
void *arg0, void *arg1, s32 arg2
#else
u32 arg0, s32 arg1, s32 arg2
#endif
) {
    if (arg0 == fn_8010B228("IID_VULNERARY")) {
        fn_800E709C(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_DETOXDRUG")) {
        fn_800E6F7C(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_HOLYWATER")) {
        fn_800E700C(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_ELIXIR")) {
        fn_800E712C(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_JACKLIGHT")) {
        fn_800E73B0(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_LIVE")) {
        fn_800E7670(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_RELIVE")) {
        fn_800E76B8(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_RECOVER")) {
        fn_800E7700(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_REBLOW")) {
        fn_800E7748(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_RESERVE")) {
        fn_800E7898(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_REST")) {
        fn_800E78E0(arg1, arg2);
        return;
    }
    if (arg0 == fn_8010B228("IID_SILENCE")) {
        fn_800E7928(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_ELSILENCE")) {
        fn_800E7970(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_SLEEP")) {
        fn_800E79B8(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_ELSLEEP")) {
        fn_800E7A00(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_HAMMERNE")) {
        fn_800E7A48(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_MSHIELD")) {
        fn_800E7A90(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_TORCH")) {
        fn_800E73F8(arg1, 0);
        return;
    }
    if (arg0 == fn_8010B228("IID_GODDESSROD")) {
        fn_800E7898(arg1, arg2);
        return;
    }
    if (arg0 == fn_8010B228("IID_MATRONA")) {
        fn_800E7748(arg1, 0);
    }
}
