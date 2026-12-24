// fn_800A47AC: battle camera, recompute the target position and view flags.
// Exact (round m31): fn_800A4D88 returns Vec by value; `Vec a = fn_800A4D88(b);`
// gives the original's temp + word copy in the blend branch, and
// `b->m30 = fn_800A4D88(b);` the float copy in the other branch.
#include "game/rG_800A3D88/chr.h"
#include "game/rG_800A3D88/u_800A4420.h"

// Battle camera: recompute the target position and view flags.
extern "C" {
struct Tgt { u8 p[0x54]; s8 m54; u8 p55[0x78 - 0x55]; void* m78; u8 p7c[4]; Tgt* m80; };
struct Body {
    u8 p[0x30];
    Vec m30;
    u8 p3c[0x60 - 0x3C];
    f32 m60, m64, m68;
    u8 p6c[3];
    u8 m6f;
    u8 p70[2];
    u16 m72;
    u8 p74[0x94 - 0x74];
    Tgt* m94;
    Tgt* m98;
    Tgt* m9c;
    Tgt* mA0[2];
};
void* fn_800A7460(void*, const char*);
Vec fn_800A4D88(Body*);
f32 fn_800A5120(Body*);
f32 fn_8001EF30(f32, f32, f32, f32);
f32 fn_800A526C(Body*);
int fn_800BD280(Tgt*);
void fn_800B056C(Tgt*);
void fn_800B08B0(Tgt*);
static inline Tgt* Target(Body* b) {
    Tgt* t = b->m98;
    if (t == NULL) return NULL;
    switch (b->m72 & 0xE000) {
    case 0:
    case 0x4000:
    case 0x8000:
    case 0xA000:
        return t;
    case 0x2000:
        return t->m80;
    case 0x6000:
        return b->m94;
    }
    return NULL;
}
#if !TARGET_PC
// .sdata2 order: the original pools the int-to-double conversion constant (lbl_804CD2A0,
// first used by fn_800A4A98) between 1.0f and 0.125f (lbl_804CD29C, lbl_804CD2A8). MWCC makes
// float literals while parsing, the conversion constant while generating code: this dead
// helper (force_active off, dead-stripped) makes 1.0f and the conversion constant first
// (declared, so the TU generator keeps it: it drops pool helpers nobody names).
void fe10_sdata2_order_800A47AC(void);
#pragma push
#pragma force_active off
void fe10_sdata2_order_800A47AC(void) { volatile float f; volatile double d; volatile int i = 0; f = 1.0f; d = i; }
#pragma pop
#endif
void fn_800A47AC(Body* b, int mode) {
    Tgt* t;
    Tgt* u;
    Body* q2;
    Body* q;
    bool side;
    int i;
    int i2;
    side = 0;
    t = Target(b);
    if (t != NULL) {
        if (t->m54 == 1) side = 1;
        if (t->m78 != NULL && fn_800A7460(t->m78, STR_CAM_FLIP) != NULL) {
            side = side == 0;
        }
    }
    b->m6f = side;
    if (mode != 0) {
        Vec a = fn_800A4D88(b);
        f32 v = fn_800A5120(b);
        b->m30.x = fn_8001EF30(b->m30.x, a.x, 1.0f, 0.125f);
        b->m30.y = a.y;
        b->m30.z = a.z;
        b->m60 = fn_8001EF30(b->m60, v, 1.0f, 0.125f);
    } else {
        b->m30 = fn_800A4D88(b);
        b->m60 = fn_800A5120(b);
    }
    b->m64 = 1.0f;
    b->m68 = fn_800A526C(b);
    if (b->m72 & 0x100) {
        for (q = b, i = 0; i < 2; i++, q = (Body*)((u8*)q + 4)) {
            u = q->mA0[0];
            if (fn_800BD280(u)) {
                if (u == Target(b)) fn_800B056C(u);
                else fn_800B08B0(u);
            }
        }
    } else {
        for (q2 = b, i2 = 0; i2 < 2; i2++, q2 = (Body*)((u8*)q2 + 4)) {
            if (fn_800BD280(q2->mA0[0])) fn_800B056C(q2->mA0[0]);
        }
    }
    b->m9c = t;
}
}
