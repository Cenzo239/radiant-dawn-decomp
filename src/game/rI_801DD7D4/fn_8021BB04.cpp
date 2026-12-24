/* fn_8021BB04: draw callback of the flipping card widget (registered by fn_8021BFC0). Sets a 30 degree
   perspective over the widget's rectangle, rotates the quad about Y by the layer angle, scales it by the
   inherited scale chain, darkens the colour, draws one textured quad (mirrored while the back faces the
   camera, 90..270 degrees) and restores the viewport.
   Levers: the colour is a GXColor passed by value. The callee owns that copy, so its byte loads may be
   scheduled across the volatile FIFO stores; a `u8*` parameter keeps them after the stores. The halves are
   `/ 2.0f`: `* 0.5f` puts the constant first in the fmuls. scaleX is fn_801E3300 expanded to its inline
   depth; inline locals are coloured in reverse declaration order, hence `t, r, q, p` and `v .. v3`. The
   function's own floats are declared where they are first used. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
struct C4 { u8 r, g, b, a; };
struct W { u8 p[0xa]; s16 x0, y0, x1, y1; u8 p12[0x1a]; f32 sx, sy, sz; u32 flags; W* parent; };
struct LY { W* o; f32 ang; };
extern "C" {
void fn_80312E5C(f32* m, f32 fovy, f32 aspect, f32 n, f32 f); /* C_MTXPerspective */
void fn_80307D98(f32* m, int type);                            /* GXSetProjection */
void fn_803080BC(f32* vp);                                     /* GXGetViewportv */
void fn_80308090(f32 x, f32 y, f32 w, f32 h, f32 nz, f32 fz);  /* GXSetViewport */
void fn_80312654(f32* m, int axis, f32 rad);                   /* PSMTXRotRad */
void fn_80312954(f32* a, f32* b, f32 x, f32 y, f32 z);         /* PSMTXScaleApply */
void fn_803128E0(f32* a, f32* b, f32 x, f32 y, f32 z);         /* PSMTXTransApply */
void fn_80307E48(f32* m, int id);                              /* GXLoadPosMtxImm */
void fn_80304314(int, int, int);                               /* GXBegin */
f64 fn_80295A18(f64);                                          /* tan */
void fn_80021784(int);
void fn_80021B68(int);
int fn_801D09F0(void);
u32* fn_801E2204(void*, s16*, s16*);
f32 fn_801E3300(W*);
}
union WG { f32 f; u8 b; };
#if TARGET_PC
/* Host: no write-gather pipe at 0xCC008000; writes go to a dummy */
static volatile WG WGPIPE;
#else
volatile WG WGPIPE : 0xCC008000;
#endif
static inline void pos3(f32 x, f32 y, f32 z) { WGPIPE.f = x; WGPIPE.f = y; WGPIPE.f = z; }
static inline void col4(u8 r, u8 g, u8 b, u8 a) { WGPIPE.b = r; WGPIPE.b = g; WGPIPE.b = b; WGPIPE.b = a; }
static inline void tex2(f32 s, f32 t) { WGPIPE.f = s; WGPIPE.f = t; }
static inline f32 scaleX(W* o) {
    W* t;
    W* r;
    W* q;
    W* p;
    f32 v, v1, v2, v3;
    v = o->sx;
    p = o->parent;
    if (p != NULL) {
        v1 = p->sx;
        q = p->parent;
        if (q != NULL) {
            v2 = q->sx;
            r = q->parent;
            if (r != NULL) {
                v3 = r->sx;
                t = r->parent;
                if (t != NULL) v3 *= fn_801E3300(t);
                v2 *= v3;
            }
            v1 *= v2;
        }
        v *= v1;
    }
    return v;
}
extern "C" void fn_8021BB04(LY* l, C4 c, int a, int k, f32 z) {
    f32 m[16];
    f32 mt[12];
    f32 vp[6];
    s16 pos[2];
    BOOL back;
    W* o = l->o;
    if (o != NULL) {
        if (o->parent != NULL) {
            fn_801E2204(o->parent, pos, &o->x0);
        } else {
            pos[0] = o->x0;
            pos[1] = o->y0;
        }
        back = FALSE;
        if (90.0f <= l->ang && l->ang < 270.0f) back = TRUE;
        f32 x = pos[0];
        f32 y = pos[1];
        f32 w = (s16)(o->x1 - o->x0);
        f32 h = (s16)(o->y1 - o->y0);
        f32 hw = w / 2.0f;
        f32 hh = h / 2.0f;
        f32 fov = 30.0f;
        fn_80312E5C(m, fov, w / h, 1.0f, 1000.0f);
        fn_80307D98(m, 0);
        fn_803080BC(vp);
        fn_80308090(x, y, w, h, vp[4], vp[5]);
        f32 s = scaleX(o);
        fn_80312654(mt, 'Y', 0.017453292f * l->ang);
        fn_80312954(mt, mt, fn_801D09F0() ? 0.7638191f * s * s : s, s, s);
        fn_803128E0(mt, mt, 0.0f, 0.0f, -(hh / (f32)fn_80295A18(0.017453292f * (fov / 2.0f))));
        fn_80307E48(mt, 0);
        fn_80021784(0);
        fn_80021B68(0);
        c.r = c.r * k >> 7;
        c.g = c.g * k >> 7;
        c.b = c.b * k >> 7;
        c.a = c.a * a >> 8;
        fn_80304314(0x98, 0, 4);
        pos3(-hw, hh, z);
        col4(c.r, c.g, c.b, c.a);
        tex2(back ? w : 0.0f, 0.0f);
        pos3(hw, hh, z);
        col4(c.r, c.g, c.b, c.a);
        tex2(back ? 0.0f : w, 0.0f);
        pos3(-hw, -hh, z);
        col4(c.r, c.g, c.b, c.a);
        tex2(back ? w : 0.0f, h);
        pos3(hw, -hh, z);
        col4(c.r, c.g, c.b, c.a);
        tex2(back ? 0.0f : w, h);
        fn_80021B68(2);
        fn_80308090(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    }
}
