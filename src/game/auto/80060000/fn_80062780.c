#include "game/auto/m2c_prelude.h"
#include "game/auto/80060000/u_800607A0.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * fn_8010B094(int);
#endif

s32 fn_80062780(s8 *arg0) {
    f32 var_f2;
    u8 temp_r0;

    temp_r0 = M2C_FIELD(fn_8010B094(M2C_FIELD(arg0, u8 *, 0x10)), u8 *, 0x89);
    var_f2 = 0.0f;
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        var_f2 += M2C_FIELD(arg0, f32 *, 0x24);
        break;
    case 1:
        var_f2 += M2C_FIELD(arg0, f32 *, 0x28);
        break;
    case 2:
        var_f2 += M2C_FIELD(arg0, f32 *, 0x2C);
        break;
    case 3:
        var_f2 += M2C_FIELD(arg0, f32 *, 0x28);
        var_f2 += M2C_FIELD(arg0, f32 *, 0x2C);
        break;
    case 4:
        var_f2 += M2C_FIELD(arg0, f32 *, 0x24);
        var_f2 += M2C_FIELD(arg0, f32 *, 0x28);
        var_f2 += M2C_FIELD(arg0, f32 *, 0x2C);
        break;
    }
    if (999999.0f < var_f2) {
        var_f2 = 999999.0f;
    }
    return (s32) var_f2;
}

