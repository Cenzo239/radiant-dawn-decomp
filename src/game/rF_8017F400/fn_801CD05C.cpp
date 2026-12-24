/* fn_801CD05C: bend a bone chain towards (x, y): rotate the node by a falloff of the distance, then its x8 and x0 chains.
 * The original inlines the recursive fn_801CCCBC (x8 chain) and fn_801CCE8C (x0 chain) three levels deep. This compiler
 * inlines a self-recursive callee only one level, so each level is written out as its own inline (K1..K3, J1..J3) with
 * the same body as the exact fn_801CCCBC.c; the deepest one calls the real function. The levels' matrices are locals of
 * fn_801CD05C, passed by reference. The type of fn_8001ECE4's easing mode (u8) is a guess; `int` merges the literal with
 * the depth value 2. */
#include "game/rF_8017F400/types.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct BN { struct BN* x0; u8 pad4[4]; struct BN* x8; u8 padC[0xE0]; u32 xEC; } BN;
extern f32 fn_8001ECE4(u8, f32, f32, f32, f32);
extern f32 fn_8001EF30(f32, f32, f32, f32);
extern void fn_803128AC(Mat34*, f32, f32, f32);
extern void fn_80312378(Mat34*, Mat34*, Mat34*);
extern void fn_80007860(void*, int, Mat34*);
extern void fn_8001E9E4(Mat34*, Vec3*);
extern f32 fn_80313508(Vec3*);
extern int fn_801CCCBC(BN* n, Mat34* mats, int d, f32 t);
extern int fn_801CCE8C(BN* n, Mat34* mats, int d, f32 t);

/* r: this level's matrix, r2 and r3: those of the levels below */
#define LEVEL(NAME, NEXT, LINK) \
static inline int NAME(BN* n, Mat34* mats, int d, f32 t, Mat34& r, Mat34& r2, Mat34& r3) { \
    int start = d; \
    f32 end; \
    f32 begin; \
    Mat34* g; \
    if (n->LINK == 0) return d; \
    d++; \
    end = (f32)NEXT; \
    begin = (f32)start; \
    t = fn_8001ECE4(2, t, 0.0f, end, begin); \
    fn_803128AC(&r, 0.0f, t, 0.0f); \
    g = &mats[n->xEC >> 20]; \
    fn_80312378(&r, g, g); \
    return start; \
}
LEVEL(K3, fn_801CCCBC(n->x8, mats, d, t), x8)
LEVEL(K2, K3(n->x8, mats, d, t, r2, r3, r3), x8)
LEVEL(K1, K2(n->x8, mats, d, t, r2, r3, r3), x8)
LEVEL(J3, fn_801CCE8C(n->x0, mats, d, t), x0)
LEVEL(J2, J3(n->x0, mats, d, t, r2, r3, r3), x0)
LEVEL(J1, J2(n->x0, mats, d, t, r2, r3, r3), x0)

void fn_801CD05C(void* mdl, BN* n, Mat34* mats, f32 x, f32 y) {
    Mat34 m;
    Vec3 p;
    Vec3 dv;
    Mat34 r;
    f32 f, t;
    fn_80007860(mdl, n->xEC >> 20, &m);
    fn_8001E9E4(&m, &p);
    dv.x = p.x - x;
    dv.y = 0.0f;
    dv.z = p.y - y;
    f = fn_80313508(&dv);
    if (f < 1.0f) {
        {
            f32 w = 1.0f - f;
            t = fn_8001EF30(0.0f, -2.0f, 1.0f, w);
        }
        fn_803128AC(&r, 0.0f, t, 0.0f);
        fn_80312378(&r, &mats[n->xEC >> 20], &mats[n->xEC >> 20]);
        {
            int depth = 1;
            Mat34 a3, a2, a1, b3, b2, b1;
            if (n->x8) K1(n->x8, mats, depth, t, a1, a2, a3);
            if (n->x0) J1(n->x0, mats, depth, t, b1, b2, b3);
        }
    }
}
}
