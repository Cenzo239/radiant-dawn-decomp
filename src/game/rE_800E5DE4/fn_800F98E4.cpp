/*
 * fn_800F98E4 (guessed: drawShadow): draws a unit's ground shadow, optionally stretched between two joints of
 * its model. m: map unit, a, b: joint indices (both >= 0: two-joint shadow), alphaMul: 0..255 fade.
 *
 * The alpha is alphaMul * the model's alpha / 255. The size falls off with the height above the map
 * (fn_801142F0), capped at 5; nothing is drawn at size 0. A two-joint shadow sits halfway between the joints and
 * is turned along the line between them; a one-point shadow follows the model, joint unkC8 or the position.
 * The camera inline of mapcam.h (fn_800F33A4's body) builds the texture projection for matrix 0x1E
 * (GXLoadTexMtxImm), and fn_800F280C draws the tiles around the centre. fn_8017DA30(0x100) is a debug switch:
 * markers at both joints.
 *
 * What it takes to match:
 * - The centre (cx, cy) is a pair of its own, copied from the unit's position (x, y) before the first call and
 *   replaced in the two-joint case. The copies leave no instruction, but they take two slots while the first
 *   block is scheduled before register allocation; that puts the 255 magic, the sign bit and the address of
 *   lbl_803EC898 in their registers. With a single pair of variables 10-14 words of that block differ.
 * - w and h get their 0.2 before the angle is converted to degrees: that is the order of the two literals in
 *   the unit (0.2, 57.29578); the code is the same either way.
 * - UnitPos is the body of the exact fn_800F7790, with the position as a by-value inline parameter.
 * - Avg() for the midpoint sets the float registers.
 *
 * Constants: addressed as lbl_80367A58 (the start of the original file's .rodata) + offset, so this function is
 * exact only in an object whose .rodata starts there: see mapro_def.h.
 */
#include "game/rE_800E5DE4/mapunit.h"
#include "game/rE_800E5DE4/u_800F201C.h"
#include "game/rE_800E5DE4/mapro_def.h"
#include "game/rE_800E5DE4/mapcam.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_803EC898[];
extern Vec fn_800076E8(void* actor, s32 idx);
extern void fn_8001E9E4(const f32 (*m)[4], Vec* v);
extern f32 fn_8001EF30(f32, f32, f32, f32);
extern void fn_80021F7C(int, int, int, int);
extern void fn_800F280C(GXColor col, int p, f32 x, f32 y);
extern f32 fn_801142F0(void* map, f32 x, f32 y);
extern u64 fn_8017DA30(u64 mask);
extern double fn_80295A90(double x);
extern void fn_80307F10(f32*, int, int);
extern void fn_80313460(const Vec*, const Vec*, Vec*);
extern void fn_803134C4(const Vec*, Vec*);
extern f32 fn_8031354C(const Vec*, const Vec*);

static inline Vec XY0(f32 x, f32 y)
{
    Vec v = {0.0f, 0.0f, 0.0f};
    v.x = x;
    v.y = y;
    return v;
}

static inline void SetXY0(Vec& d, f32 x, f32 y) { d = (Vec){x, y, 0.0f}; }
extern const char lbl_804CDAB0[], lbl_804CDAB4[], lbl_804CDAB8[], lbl_804CDABC[];
extern void pool_use(const void*, ...);
/*
 * Scaffolding, only for checking this file on its own: the constants the earlier functions of the original file
 * put between lbl_80367AA0 and this function's (fn_800F2B04, fn_800F33A4, fn_800F6AEC, fn_800F8C2C).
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
    pool_use(mapro::lbl_80367A58, MAPRO_COLORS, a, b, &up, names, c);
}

static inline void Lower(Vec& d, Vec p, f32 h)
{
    d.x = p.x;
    d.y = p.y;
    d.z = p.z - h;
}
static inline Vec UnitPos(MapUnit* m)
{
    Vec v;
    if (m->flags & 2) {
        u8* model = m->model;
        if (m->unkC8 < 0) {
            fn_8001E9E4((const f32 (*)[4])(model + 0x10), &v);
            v.z -= 0.5f;
        } else {
            v = fn_800076E8(model, m->unkC8);
        }
    } else {
        Lower(v, *(Vec*)&m->x, 0.5f);
        Vec o = *(Vec*)&m->offX;
        fn_80313460(&v, &o, &v);
    }
    return v;
}

static inline f32 Avg(f32 a, f32 b) { return (a + b) / 2.0f; }
void fn_800F98E4(MapUnit* m, int a, int b, int alphaMul)
{
    mapcam::Mtx34 mv;
    Vec p1;
    Vec p0;
    f32 x = m->x;
    f32 y = m->y;
    f32 z = m->z;
    f32 cx = x;
    f32 cy = y;
    u8* actor = m->model;
    int alpha = alphaMul * m->unk33 / 255;
    f32 d = -(z - fn_801142F0(lbl_803EC898, x, y));
    f32 scale;
    f32 size;
    f32 w, h;
    f32 ang;
    if (d > 5.0f) {
        d = 5.0f;
    }
    scale = fn_8001EF30(1.0f, 0.1f, 5.0f, d);
    size = 0.0001f * (4.0f * (scale * (0.06f * (f32)(m->unkC6 * lbl_804CA4AC))));
    if (0.0f == size) {
        return;
    }
    if (a >= 0 && b >= 0) {
        p0 = fn_800076E8(actor, a);
        p1 = fn_800076E8(actor, b);
        ang = 0.0f;
        cx = Avg(p0.x, p1.x);
        cy = Avg(p0.y, p1.y);
        w = cx - p0.x;
        h = cy - p0.y;
        if (0.0f != w || 0.0f != h) {
            Vec ref = {1.0f, 0.0f, 0.0f};
            Vec dir = XY0((int)(1000.0f * w), (int)(1000.0f * h));
            f32 c;
            f32 r;
            fn_803134C4(&dir, &dir);
            c = fn_8031354C(&ref, &dir);
            if (c > 1.0f) {
                c = 1.0f;
            }
            if (c < -1.0f) {
                c = -1.0f;
            }
            r = fn_80295A90(c);
            if (h < 0.0f) {
                r *= -1.0f;
            }
            SetXY0(dir, w, h);
            mapcam::fn_80312654(mv, 'z', -r);
            mapcam::fn_80312DB4(mv, &dir, &dir);
            w = 0.2f + dir.x;
            h = 0.2f + dir.y;
            ang = 57.29578f * r;
        }
        w *= scale;
        h *= scale;
        if (w < size) {
            w = size;
        }
        if (h < size) {
            h = size;
        }
        mapcam::Cam(MAPRO_EYE_DIR, 0, mv, cx, cy, h, w, ang);
        if (fn_8017DA30(0x100)) {
            /* debug: draw markers at both end points instead */
            GXColor c = {0xff, 0xff, 0xff, alpha};
            mapcam::Cam(MAPRO_EYE_DIR, 0, mv, p0.x, p0.y, 0.2f, 0.2f, 0.0f);
            fn_80307F10(&mv[0][0], 0x1E, 0);
            fn_80021F7C(0, 0, 0, 0x1E);
            fn_800F280C(c, 1, cx, cy);
            mapcam::Cam(MAPRO_EYE_DIR, 0, mv, p1.x, p1.y, 0.2f, 0.2f, 0.0f);
            fn_80307F10(&mv[0][0], 0x1E, 0);
            fn_80021F7C(0, 0, 0, 0x1E);
            fn_800F280C(c, 1, cx, cy);
            return;
        }
    } else {
        Vec pos = UnitPos(m);
        mapcam::Cam(MAPRO_EYE_DIR, 0, mv, pos.x, pos.y, size, size, 0.0f);
    }
    fn_80307F10(&mv[0][0], 0x1E, 0);
    fn_80021F7C(0, 0, 0, 0x1E);
    {
        GXColor c = {0xff, 0xff, 0xff, alpha};
        fn_800F280C(c, 1, cx, cy);
    }
}
}
