#include "game/auto/m2c_prelude.h"
#include "game/rP_80105B04/u_80109B18.h"

/* A chapter by its place in the table. */
ChapterData* fn_8010B0CC(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= lbl_804CB7D0) {
        return 0;
    }
    return &lbl_804CB7D4[i];
}
