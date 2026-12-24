#include "game/auto/m2c_prelude.h"
#include "game/rP_80105B04/u_80109B18.h"

/* A character by number (from 1; 0 = none). */
PersonData* fn_8010B1B4(s32 no) {
    if (no == 0) {
        return 0;
    }
    return &lbl_804CB794[no - 1];
}
