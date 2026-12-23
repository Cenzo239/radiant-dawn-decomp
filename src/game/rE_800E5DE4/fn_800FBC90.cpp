/*
 * fn_800FBC90: exact. Draws a model with a random animation frame (picked in [lo, hi)) and a grey tint of
 * 0x40 or 0x80 per the unit's flag bit 0, then restores the model's colour and frame.
 *
 * Shape notes: `u` is read before `f`; with the random frame computed through own locals (`n`, `t`) instead
 * of one expression, `u` has few enough interfering temporaries to be coloured after the parameters (r26).
 */
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
typedef struct UData { u8 pad[0x10C]; u32 v10C; } UData;
typedef struct Rng { u8 pad[0x14]; int lo; int hi; } Rng;
typedef struct Mdl { u32 flags; u8 pad4[4]; GXColor c; u8 padC[0x4C]; f32 f58; u8 pad5C[0x28]; Rng* r; UData* u; } Mdl;
extern "C" {
extern u32 fn_8017FA1C(void);
extern void fn_80013C54(Mdl*, Rng*, void*, void*, void*);
extern void fn_800140A0(Mdl*, void*);
extern void fn_80013CF0(Mdl*, void*, void*);
extern void fn_800125A8(Mdl*, Rng*, void*, void*);
void fn_800FBC90(Mdl* m, void* b, void* c, void* d) {
    Rng* r = m->r;
    GXColor sv = m->c;
    UData* u = m->u;
    f32 f = m->f58;
    u32 range;
    if (r) {
        range = r->hi - r->lo;
        u32 n = fn_8017FA1C();
        n %= range;
        int t = r->lo + n;
        m->f58 = t;
    }
    if (u->v10C & 1) {
        m->c.r = 0x40;
        m->c.g = 0x40;
        m->c.b = 0x40;
    } else {
        m->c.r = 0x80;
        m->c.g = 0x80;
        m->c.b = 0x80;
    }
    fn_80013C54(m, r, b, c, d);
    fn_800140A0(m, b);
    fn_80013CF0(m, b, c);
    fn_800125A8(m, r, b, c);
    m->c = sv;
    m->f58 = f;
}
}
