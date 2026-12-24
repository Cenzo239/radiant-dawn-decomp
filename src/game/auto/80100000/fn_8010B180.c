#include "game/auto/m2c_prelude.h"
#include "game/rP_80105B04/u_80109B18.h"

/* A group by number. */
GroupData* fn_8010B180(s32 no) {
    if (no < 0) {
        return 0;
    }
    if (no >= lbl_804CB7DC) {
        return 0;
    }
    return &lbl_804CB7E0[no];
}
