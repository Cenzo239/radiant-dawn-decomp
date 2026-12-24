#include "game/rG_800A3D88/types.h"

// Trail of a weapon in the hand: adds four points between the last frame and this one, so that fast swings are smooth.
extern "C" {
struct M2 { u8 p[0x58]; f32 frame; };
struct Ch3 { u8 p[0x30]; M2* m30; u8 p34[0x1C]; u32 m50; };
struct E3 { u8 p[0x3C]; Ch3* m3c; u8 p40[4]; s16 m44; u16 m46; };
struct T3 { u8 p[0x18]; E3* m18; };
void fn_80178254(T3*);
void* fn_800078E4(M2*, int);
void fn_80007A00(M2*, u32);
void fn_8000F3E4(void*, u32);
f32 fn_80006CF8();
void fn_80007DE8(M2*);
void fn_800BFA4C(E3*);
void fn_801780B8(T3*);
void fn_80007A5C(M2*, u32);
void fn_80178364(T3*);
void fn_80178C98(T3*);
#pragma use_lmw_stmw off
void fn_800C0A88(T3* t) {
    Ch3* c;
    int n;
    int i;
    void* h;
    f32 sv;
    E3* e;
    M2* m;

    e = t->m18;
    c = e->m3c;
    n = e->m44;
    m = c->m30;
    fn_80178254(t);
    if (!(c->m50 & 0x100) && !(e->m46 & 2)) {
        h = fn_800078E4(m, n);
        fn_80007A00(m, 0x10000000);
        fn_8000F3E4(h, 0x10000000);
        sv = m->frame;
        m->frame = sv - 1.0f;
        int d = 4;
        f32 step = fn_80006CF8() / (f32)d;
        for (i = 0; i < 3; i++) {
            m->frame += step;
            fn_80007DE8(m);
            fn_800BFA4C(e);
            fn_801780B8(t);
        }
        m->frame = sv;
        fn_80007DE8(m);
        fn_800BFA4C(e);
        fn_80007A5C(m, 0x10000000);
    }
    fn_801780B8(t);
    fn_80178364(t);
    fn_80178C98(t);
}
}
