#include "game/auto/m2c_prelude.h"
#include "game/rP_80105B04/u_80109B18.h"

/* An item by number (from 1; 0 = none). */
ItemData* fn_8010B204(s32 no) {
    if (no == 0) {
        return 0;
    }
    return &lbl_804CB7A4[no - 1];
}
