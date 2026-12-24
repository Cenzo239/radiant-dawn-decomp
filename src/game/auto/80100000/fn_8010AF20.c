#include "game/auto/m2c_prelude.h"
#include "game/rP_80105B04/u_80109B18.h"

/* An effect by number. */
EffectData* fn_8010AF20(s32 no) {
    if (lbl_804CB7C8 < no) {
        return 0;
    }
    return &lbl_804CB7CC[no];
}
