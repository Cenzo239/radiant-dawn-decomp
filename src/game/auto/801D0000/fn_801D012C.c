#include "game/auto/m2c_prelude.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036EA40) */
#if TARGET_PC
FE10_PROTO char * fn_800D0864(const char*);
FE10_PROTO char * fn_8011A054(void *);
FE10_PROTO void * fn_801CFF0C(void *, int);
#else
s32 fn_800D0864(const char*);
s32 fn_8011A054(s32);
s32 fn_801CFF0C();
#endif

s32 fn_801D012C(
#if TARGET_PC
void *arg0, s32 arg1
#else
s32 arg0, s32 arg1
#endif
) {
#if TARGET_PC
    void *var_r3;
#else
    s32 var_r3;
#endif

    switch (arg1) {                                 /* irregular */
    case 0x6F:
        var_r3 = fn_800D0864("MO_\x95\x4B\x8E\x45"); /* critical hit */
        break;
    case 0x6D:
        var_r3 = fn_800D0864("MO_\x83\x6D\x81\x5B\x83\x5F\x83\x81\x81\x5B\x83\x57"); /* no damage */
        break;
    case 0x7E:
        var_r3 = fn_800D0864("MO_\x93\xC5"); /* poison */
        break;
    default:
        var_r3 = fn_801CFF0C(arg0, arg1);
        if (var_r3 != 0) {
            var_r3 = fn_8011A054(var_r3);
        } else {
            var_r3 = 0;
        }
        break;
    }
    if (var_r3 != 0) {
        if (arg1 == 0x6F) {
            return 1;
        }
        if (fn_801CFF0C(arg0, arg1) != 0) {
            return 1;
        }
        goto block_17;
    }
block_17:
    return 0;
}
