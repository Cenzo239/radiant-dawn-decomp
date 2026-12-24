#include "game/auto/m2c_prelude.h"
f64 fn_802952C8();

f32 fn_80176A4C(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f1;
    f32 temp_f31;
    f32 var_f3;

    temp_f1 = farg2 - farg0;
    temp_f31 = farg3 - farg1;
    if ((temp_f1 < 0.001f) && (temp_f1 > -0.001f)) {
        if (temp_f31 > 0.0f) {
            return 0.0f;
        }
        return 180.0f;
    }
    var_f3 = 57.29578f * (f32) fn_802952C8(temp_f1 / temp_f31);
    if (temp_f31 < 0.0f) {
        var_f3 += 180.0f;
    }
    return -((360.0f * (f32) (s32) (var_f3 / 360.0f)) - var_f3);
}
