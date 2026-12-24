#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800BEEF4.h"

// Weapon of a battle character: more arrows beside the first one, each a weapon process of its own.
extern "C" {
struct Ef { u8 p[0x38]; void* m38; int m3c; u8 p40[4]; s16 m44; u16 m46; f32 m48, m4c, m50; };
extern u8 lbl_803825A8[];
void fn_800829CC(Ef*, void*);
f32 fn_800A84A4(const char*);
Ef* fn_80081050(void*, Ef*);
void fn_800BF148(Ef*);
void fn_800C0F44(Ef*, int);
#pragma use_lmw_stmw on
void fn_800BF444(Ef* e, int n, int k) {
    fn_800829CC(e, lbl_803825A8);
    Ef* c; int i;
    f32 d = -fn_800A84A4(STR_ARROW_SPACING);
    for (i = 0; i < n; i++) {
        f32 y = d * (f32)(i + 1);
        c = fn_80081050(lbl_803825A8, e);
        c->m38 = e->m38;
        fn_800BF148(c);
        s16 v = e->m44;
        c->m3c = e->m3c;
        c->m44 = v;
        c->m48 = 0.0f;
        c->m4c = y;
        c->m50 = 0.0f;
        c->m46 |= 0x10;
        fn_800C0F44(c, k);
    }
}
void fn_800BF608(Ef* e, int n, int k) {
    e->m46 |= 0x10;
    fn_800C0F44(e, k);
    if (n > 1) {
        fn_800829CC(e, lbl_803825A8);
        int i; Ef* c;
        f32 d = -fn_800A84A4(STR_ARROW_SPACING);
        for (i = 0; i < n - 1; i++) {
            f32 y = d * (f32)(i + 1);
            c = fn_80081050(lbl_803825A8, e);
            c->m38 = e->m38;
            fn_800BF148(c);
            s16 v = e->m44;
            c->m3c = e->m3c;
            c->m44 = v;
            c->m48 = 0.0f;
            c->m4c = y;
            c->m50 = 0.0f;
            c->m46 |= 0x10;
            fn_800C0F44(c, k);
        }
    }
}
}
