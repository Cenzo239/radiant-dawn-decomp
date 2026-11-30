/* fn_80144324 (round m39 rewrite; was 0x188 bytes, 78 of 98 words; now size right, 30 of 101 words).
 * Cloud layer scroll: if the weather proc (fn_80083B84(lbl_80386540)) is active and fn_80068D74() allows it,
 * advance the cloud texture offset (+0x30, +0x34) by wind (+0x48, +0x4C) * speed (+0x3C), build a look-at
 * from eye (32 + x, 32 + y, 10) to target (32 + x, 32 + y, -10) with up (0, -1, 0), a light ortho of
 * +-32, and store ortho * view at +0x3C.
 * lbl_80369A08 is not a table: it is the four aggregate-initialiser templates of the file (target
 * {0,0,-10}, eye {0,0,10}, a third {0,-1,0} at +0x18 and up {0,-1,0} at +0x24), addressed off one hoisted
 * base. Templates are created in parse order, so Target/Eye as inlines (like exact fn_800FB398) plus an
 * unused Pad() inline before the function give the right offsets (Pad stands in for whatever owns +0x18).
 * Left: the stack is exactly mirrored (ours: tgt 0x38, eye 0x2C, up 0x20, Target/Eye locals 0x14/0x08;
 * original: tgt 0x08, eye 0x14, up 0x20, locals 0x2C/0x38), and the eye's re-reads of x30/x34 load in
 * the other order. Same shape as fn_800FA590 (rE). Draft: build/tmp/m39/a/c4324_1.cpp. */
/* Cloud layer scroll: moves the texture offset and rebuilds its projection matrix. */
#include "game/rL_80133EB4/types.h"
struct Mtx { f32 m[12]; };
struct Mtx44 { f32 m[12]; };
struct Cloud {
    u8 pad0[0x30];
    f32 x30, x34;
    u8 pad38[4];
    Mtx x3c;
};
struct WxP {
    u8 pad0[0x30];
    u8 x30;
    u8 pad31[0x3C - 0x31];
    f32 x3c;
    u8 pad40[8];
    f32 x48, x4c;
};
extern "C" {
extern u8 lbl_80386540[];
extern WxP* fn_80083B84(void*);
extern int fn_80068D74(void);
extern void fn_80312AC0(Mtx*, Vec*, Vec*, Vec*);
extern void fn_80312D2C(Mtx*, f32, f32, f32, f32, f32, f32, f32, f32);
extern void fn_80312378(Mtx*, Mtx*, Mtx*);

static inline Vec Target(f32 x, f32 y)
{
    Vec v = {0.0f, 0.0f, -10.0f};
    v.x = x;
    v.y = y;
    return v;
}

static inline Vec Eye(f32 x, f32 y)
{
    Vec v = {0.0f, 0.0f, 10.0f};
    v.x = x;
    v.y = y;
    return v;
}

static inline Vec Pad() { Vec v = {0.0f, -1.0f, 0.0f}; return v; }

void fn_80144324(Cloud* c) {
    WxP* w = fn_80083B84(lbl_80386540);
    if (w->x30 == 0) return;
    if (fn_80068D74() == 0) return;
    Mtx mp;
    Mtx mv;
    f32 k = 32.0f;
    c->x30 += w->x48 * w->x3c;
    c->x34 += w->x4c * w->x3c;
    Vec tgt = Target(k + c->x30, k + c->x34);
    Vec eye = Eye(k + c->x30, k + c->x34);
    Vec up = {0.0f, -1.0f, 0.0f};
    fn_80312AC0(&mv, &eye, &up, &tgt);
    fn_80312D2C(&mp, -k, k, -k, k, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_80312378(&mp, &mv, &c->x3c);
}
}
