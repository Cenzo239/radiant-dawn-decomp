#include "game/rE_800E5DE4/mapunit.h"
#include "game/rE_800E5DE4/mapro.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern void fn_80008F10(void*, u8, u8, u8);
extern void fn_80008F20(void*, u8);
void fn_800F3B90(MapUnit* m, int i) {
    ColorTable t = lbl_80367A68;
    GXColor c = t.c[i];
    void* mdl = m->model;
    if (mdl) {
        fn_80008F10(mdl, c.r, c.g, c.b);
        fn_80008F20(mdl, c.a);
    }
}
}
