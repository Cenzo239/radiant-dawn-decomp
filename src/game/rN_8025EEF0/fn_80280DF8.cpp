/* Create the proc named by lbl_80392A68 unless the boot string matches; the empty early return keeps the dead compare */
#include "game/rN_8025EEF0/types.h"
extern "C" {
extern u8 lbl_803CAB38[];
extern char lbl_80392A68[];
void* fn_8006074C(void* p);
int fn_80291188(const char* a, const char* b);
void* fn_80081050(void* a, void* b);
#pragma pool_strings on
#pragma readonly_strings on
/* The original strings of this file's pool (lbl_803738BC), in order. */
void StringPool(const char** p) {
    p[0] = "window/deadcount.cms";
    p[1] = "SFX_SYS_0315_COUNT00_09";
    p[2] = "SFX_SYS_0315_COUNT10_19";
    p[3] = "SFX_SYS_0315_COUNT20_29";
    p[4] = "SFX_SYS_0315_COUNT30";
    p[5] = "";
    p[6] = "C0315";
}
void fn_80280DF8(void* parent) {
    if (fn_80291188(*(const char**)fn_8006074C(lbl_803CAB38), "C0315") == 0) {
        void* p = fn_80081050(lbl_80392A68, parent);
        if (p == 0) return;
    }
}
}
