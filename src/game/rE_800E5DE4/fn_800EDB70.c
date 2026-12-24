#include "game/rE_800E5DE4/evproc.h"

/* Separate file: fn_800EA810 must not be visible for auto-inlining. */
void* fn_800EDB70(void* parent) {
    if (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x200) {
        return fn_800EA810(parent);
    }
    return fn_80081194(lbl_80384B90, parent);
}
