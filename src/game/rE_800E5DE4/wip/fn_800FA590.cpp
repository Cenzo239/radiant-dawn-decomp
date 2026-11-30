/* fn_800FA590 (round m39 rewrite, was 240 of 244 words with the size 0x60 short; now size right, 59 of 268 words).
 * Unit ground marker drawn with a rotated texture projection (sibling of exact fn_800FB398: Eye/Target inlines,
 * aggregate-initialised up vector and colour table, alpha stored into the template's zero slots).
 * Levers so far: the camera part as `static inline Cam(...)` taking x, y (puts c[4] at 0x60 like the original),
 * `u8 al` loaded before the camera part, fn_800076E8 returning Vec by value, no use_lmw_stmw (_savegpr_26).
 * Left: (1) .rodata offsets: the original addresses everything off lbl_80367A58 (eye template +0x48, shared
 * with the Eye inline of fn_800F98E4/fn_800FB398; colour table +0x118; up +0x128), so the file needs the pool
 * scaffolding / neighbours; templates are created in parse order (Eye inline, then colours before up);
 * (2) stack: Target/Eye locals (0x38/0x44) must sit above tgt/eye/up (0x14/0x20/0x2C), ours are below;
 * (3) f28/f29 (ang/s) and r30/r31 (pool base/al) swapped. Draft: build/tmp/m39/a/a590_10.cpp. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off
typedef f32 Mtx34[3][4];
extern "C" {
extern Vec fn_800076E8(void*, int);
extern u32 fn_8017FA1C(void);
extern void fn_80312654(f32*, int, f32);
extern void fn_80312AC0(f32*, const Vec*, const Vec*, const Vec*);
extern void fn_80312D2C(f32*, f32, f32, f32, f32, f32, f32, f32, f32);
extern void fn_80312378(f32*, f32*, f32*);
extern void fn_803128AC(f32*, f32, f32, f32);
extern void fn_80307F10(f32*, int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_800F280C(GXColor col, void* p, f32 x, f32 y);
extern void fn_800F3050(int, GXColor col, void* p, f32 x, f32 y);

static inline Vec Eye(f32 x, f32 y)
{
    Vec v = {0.0f, 0.0f, -1.0f};
    v.x = x;
    v.y = y;
    return v;
}

static inline Vec Target(f32 x, f32 y)
{
    Vec v = {0.0f, 0.0f, 0.0f};
    v.x = x;
    v.y = y;
    return v;
}

static inline void Cam(Mtx34 mv, Mtx34 tmp, Mtx34 rot, Mtx34 look, Mtx34 proj, f32 ang, f32 s, f32 x, f32 y)
{
    Vec tgt = Target(x, y);
    Vec eye = Eye(x, y);
    Vec up = {0.0f, 1.0f, 0.0f};
    if (0.0f != ang) {
        fn_80312654(&rot[0][0], 0x5A, 0.017453292f * ang);
        fn_80312AC0(&look[0][0], &eye, &up, &tgt);
        fn_80312D2C(&proj[0][0], -s, s, -s, s, 0.5f, 0.5f, 0.5f, 0.5f);
        fn_80312378(&proj[0][0], &look[0][0], &mv[0][0]);
        fn_803128AC(&tmp[0][0], -0.5f, -0.5f, 0.0f);
        fn_80312378(&rot[0][0], &tmp[0][0], &rot[0][0]);
        fn_803128AC(&tmp[0][0], 0.5f, 0.5f, 0.0f);
        fn_80312378(&tmp[0][0], &rot[0][0], &rot[0][0]);
        fn_80312378(&rot[0][0], &mv[0][0], &mv[0][0]);
    } else {
        fn_80312AC0(&look[0][0], &eye, &up, &tgt);
        fn_80312D2C(&proj[0][0], -s, s, -s, s, 0.5f, 0.5f, 0.5f, 0.5f);
        fn_80312378(&proj[0][0], &look[0][0], &mv[0][0]);
    }
}
void fn_800FA590(MapUnit* m, int k)
{
    Mtx34 mv;
    Mtx34 tmp;
    Mtx34 rot;
    Mtx34 look;
    Mtx34 proj;
    u8 al;
    f32 x = m->x;
    f32 y = m->y;
    if ((m->flags & 0x400) && m->unkC8 >= 0) {
        Vec a = fn_800076E8(m->model, m->unkC8);
        x = a.x;
        y = a.y;
    }
    f32 ang = m->unk2 + 0xB4;
    f32 s = 0.5f;
    fn_8017FA1C();
    al = m->unk33;
    Cam(mv, tmp, rot, look, proj, ang, s, x, y);
    fn_80307F10(&mv[0][0], 0x1E, 0);
    fn_80021F7C(0, 0, 0, 0x1E);
    {
        GXColor c[4] = {{0x80, 0x80, 0xFF, al}, {0xFF, 0x40, 0x40, al}, {0x40, 0xFF, 0x40, al}, {0xFF, 0xFF, 0x00, al}};
        GXColor g;
        switch (m->unkF4->unk8) {
        case 0: g = c[0]; break;
        case 1: g = c[1]; break;
        case 2: g = c[2]; break;
        case 3: g = c[3]; break;
        }
        if ((u32)m->flags2 & 1) {
            g.r = g.r >> 1;
            g.g = g.g >> 1;
            g.b = g.b >> 1;
        }
        if (k < 0) {
            fn_800F280C(g, 0, x, y);
        } else {
            fn_800F3050(k, g, 0, x, y);
        }
    }
}
}
