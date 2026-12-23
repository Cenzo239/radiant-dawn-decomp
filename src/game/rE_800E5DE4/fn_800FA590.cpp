/*
 * fn_800FA590: exact. Draws a unit's ground marker: the texture projection is rotated by the unit's angle
 * and the quad is drawn in the colour of its team, at half brightness when flag bit 0 of the unit is set.
 *
 * Constants: addressed as lbl_80367A58 (the start of the original file's .rodata) + offset (eye direction +0x48,
 * team colours +0x118, up vector +0x128), so this function is exact only in an object whose .rodata starts there:
 * see mapro_def.h.
 *
 * Shape notes: the projection is the camera inline of mapcam.h (fn_800F33A4's body); `s` is declared before `ang`
 * (f29/f28); the cast self-copy of `al` ranks it above the base of the constants (r31/r30).
 */
#include "game/rE_800E5DE4/mapunit.h"
#include "game/rE_800E5DE4/mapro_def.h"
#include "game/rE_800E5DE4/mapcam.h"
#pragma auto_inline off
extern "C" {
extern Vec fn_800076E8(void*, int);
extern u32 fn_8017FA1C(void);
extern void fn_80307F10(f32*, int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_800F280C(GXColor col, void* p, f32 x, f32 y);
extern void fn_800F3050(int, GXColor col, void* p, f32 x, f32 y);

extern const char lbl_804CDAB0[], lbl_804CDAB4[], lbl_804CDAB8[], lbl_804CDABC[];
extern void pool_use(const void*, ...);
/*
 * Scaffolding, only for checking this file on its own: the constants the earlier functions of the original file
 * put between lbl_80367AA0 and this function's (fn_800F2B04, fn_800F33A4,
 * fn_800F6AEC, fn_800F8C2C, fn_800F98E4).
 * The build drops it as long as nothing names it, comments included.
 */
void poolOrder(void)
{
    f32 a[2][2] = {{0.0f, 1.0f}, {1.0f, 0.0f}};
    f32 b[2][2] = {{0.0f, 0.0f}, {1.0f, 1.0f}};
    Vec up = {0.0f, 1.0f, 0.0f};
    const char* names[4] = {lbl_804CDAB0, lbl_804CDAB4, lbl_804CDAB8, lbl_804CDABC};
    GXColor c[4][4] = {
        {{0x40, 0x40, 0x80, 0xC0}, {0x80, 0x80, 0xFF, 0xC0}, {0x40, 0x40, 0x80, 0xC0}, {0x80, 0x80, 0xFF, 0xC0}},
        {{0x80, 0x20, 0x20, 0xC0}, {0xFF, 0x40, 0x40, 0xC0}, {0x80, 0x20, 0x20, 0xC0}, {0xFF, 0x40, 0x40, 0xC0}},
        {{0x20, 0x80, 0x20, 0xC0}, {0x40, 0xFF, 0x40, 0xC0}, {0x20, 0x80, 0x20, 0xC0}, {0x40, 0xFF, 0x40, 0xC0}},
        {{0x80, 0x80, 0x00, 0xC0}, {0xFF, 0xFF, 0x00, 0xC0}, {0x80, 0x80, 0x00, 0xC0}, {0xFF, 0xFF, 0x00, 0xC0}},
    };
    Vec axis = {1.0f, 0.0f, 0.0f};
    Vec up1 = {0.0f, 1.0f, 0.0f};
    Vec up2 = {0.0f, 1.0f, 0.0f};
    Vec up3 = {0.0f, 1.0f, 0.0f};
    Vec up4 = {0.0f, 1.0f, 0.0f};
    pool_use(mapro::lbl_80367A58, MAPRO_COLORS, a, b, &up, names, c, &axis, &up1, &up2, &up3, &up4);
}

void fn_800FA590(MapUnit* m, int k)
{
    mapcam::Mtx34 mv;
    f32 x = m->x;
    f32 y = m->y;
    if ((m->flags & 0x400) && m->unkC8 >= 0) {
        Vec a = fn_800076E8(m->model, m->unkC8);
        x = a.x;
        y = a.y;
    }
    f32 s = 0.5f;
    f32 ang = m->unk2 + 0xB4;
    fn_8017FA1C();
    u8 al = m->unk33;
    al = (u8)(int)al;
    mapcam::Cam(MAPRO_EYE_DIR, 1, mv, x, y, s, s, ang);
    fn_80307F10(&mv[0][0], 0x1E, 0);
    fn_80021F7C(0, 0, 0, 0x1E);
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
