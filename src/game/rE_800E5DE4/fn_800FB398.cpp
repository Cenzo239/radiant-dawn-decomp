/*
 * fn_800FB398: draws the marks on the ground (lbl_804CB748). Each one is a textured quad at (x, y), turned by its
 * angle, that fades out over 60 frames once its age passes 120 (alpha 0xC0 down to 0).
 *
 * What it takes to match:
 * - The quad is drawn by inlines: DrawMark hands up, eye and target by value to LoadQuadMtx. Inside an inline the
 *   locals get their stack slots from the lowest up and the arguments are evaluated from the last to the first; the
 *   temporary of the eye comes from an inline one level deeper than that of the target.
 * - The colour is copied from a record of 3 bytes by a constructor. Read by fields, the record's address would go into
 *   a register outside the loop.
 * - The eye direction lbl_80367AA0 ({0, 0, -1}) is read through a label that is not const (see mapro.h): MWCC would
 *   load a const one once, outside the loop.
 */
#include "game/rE_800E5DE4/types.h"
#include "game/rE_800E5DE4/mapro.h"
#include "game/rE_800E5DE4/u_800F201C.h"
#pragma auto_inline off
typedef f32 Mtx34[3][4];
extern "C" {
extern void fn_80006A64(void*, void*, int);
extern void fn_80022254(void*, int);
extern void fn_80021B68(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_80021B2C(int);
extern void fn_80021A08(int, int, int, int, int, int, int);
extern void fn_80021BF4(int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021C34(int);
extern void fn_803128AC(f32*, f32, f32, f32);
extern f32* fn_8000FB88(void);
extern void fn_80312378(f32*, f32*, f32*);
extern void fn_80307E48(f32*, int);
extern void fn_80021784(int);
extern void fn_80021860(int, int, int);
extern void fn_80021BA4(int, int, int, int);
extern void fn_80021808(int, int, int, int, int);
extern void fn_80021EF8(int, int);
extern f32 fn_8001E064(s32);
extern f32 fn_8001EF30(f32, f32, f32, f32);
extern void fn_80312654(f32*, int, f32);
extern void fn_80312AC0(f32*, const Vec*, const Vec*, const Vec*);
extern void fn_80312D2C(f32*, f32, f32, f32, f32, f32, f32, f32, f32);
extern void fn_80307F10(f32*, int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_800F280C(struct RgbA col, void* p, f32 x, f32 y); /* (a GXColor) */

static inline Mark* NextMark(MarkList* l, Mark* m)
{
    if (m == 0) {
        return l->head;
    }
    return m->next;
}

static inline int Fade(u8 age)
{
    int from = 0xc0;
    int a = 0xc0;
    if (age > 0x78) {
        a = fn_8001EF30(from, 0.0f, 60.0f, age - 0x78);
    }
    return a;
}

/* a GXColor made of a colour without alpha and an alpha */
struct RgbA {
    Rgb rgb;
    u8 a;
    RgbA(const Rgb& c, u8 alpha) : rgb(c), a(alpha) {}
};

static inline Vec MoveTo(Vec& dir, f32 x, f32 y)
{
    Vec v = dir;
    v.x = x;
    v.y = y;
    return v;
}

/* {x, y, -1} */
static inline Vec Eye(f32 x, f32 y) { return MoveTo(lbl_80367AA0, x, y); }

static inline Vec Target(f32 x, f32 y)
{
    Vec v = {0.0f, 0.0f, 0.0f};
    v.x = x;
    v.y = y;
    return v;
}

/* Texture matrix of a quad: looks down at it (from eye to tgt) and turns it by ang degrees. Inside an inline the
 * locals get their slots from the lowest up, and the arguments are evaluated from the last to the first. */
static inline void LoadQuadMtx(Vec up, Vec eye, Vec tgt, f32 s, f32 ang)
{
    Mtx34 mv;
    Mtx34 tmp;
    Mtx34 rot;
    Mtx34 look;
    Mtx34 proj;
    if (0.0f != ang) {
        fn_80312654(&rot[0][0], 'Z', 0.017453292f * ang);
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
    fn_80307F10(&mv[0][0], 0x1E, 0);
    fn_80021F7C(0, 0, 0, 0x1E);
}

static inline void DrawMark(Mark* m)
{
    u8 tex[0x20];
    f32 s = 0.5f;
    f32 x = fn_8001E064(m->x);
    f32 y = fn_8001E064(m->y);
    int alpha = Fade(m->age);
    fn_80006A64(lbl_804CB730, tex, 3);
    fn_80022254(tex, 0);
    f32 ang = m->angle;
    RgbA c(lbl_804CA4B0, alpha);
    LoadQuadMtx((Vec){0.0f, 1.0f, 0.0f}, Eye(x, y), Target(x, y), s, ang);
    fn_800F280C(c, 0, x, y);
}

void fn_800FB398(void)
{
    Mtx34 view;
    Mtx34 trans;
    Mark* m;
    if (lbl_804CB748->count == 0) {
        return;
    }
    fn_80021B68(2);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 1, 1, 0, 0, 2);
    fn_80021BF4(1);
    fn_80021CB4(0, 0, 0, 4);
    fn_80021C34(1);
    fn_803128AC(&trans[0][0], 0.0f, 0.0f, -0.015f);
    fn_80312378(fn_8000FB88(), &trans[0][0], &view[0][0]);
    fn_80307E48(&view[0][0], 0);
    fn_80021784(0);
    fn_80021860(1, 3, 0);
    fn_80021BA4(1, 4, 5, 7);
    fn_80021808(7, 0, 1, 7, 0);
    fn_80021EF8(0, 0);
    for (m = 0; (m = NextMark(lbl_804CB748, m)) != 0;) {
        DrawMark(m);
    }
}
}
