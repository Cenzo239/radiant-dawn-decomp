/* Config menu cursor draw: slide, pulsing alpha and a three-piece bar. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
typedef struct GXColor2 { u8 r, g, b, a; } GXColor2;
typedef struct TexH { u16 x0, x2; } TexH;
typedef struct Cfg { u8 pad[0x30]; void* arch; u8 pad34[0x49 - 0x34]; u8 x49; s16 x4a, x4c, x4e, x50, x52, x54; } Cfg;
typedef s64 OSTime;
extern OSTime OSGetTime(void);
#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
extern double fn_80295940(double);
extern f32 fn_8017F68C(int, f32, f32, f32, f32);
extern void fn_801BCA5C(f32);
extern void fn_800712E8(int, int, int);
extern void* fn_80006A0C(void*, int);
extern u8* fn_800CD204(int);
extern void fn_801BC88C(void* a, int b, GXColor2* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
#define COL1(c) { u8* cp = fn_800CD204(1); c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = alpha; }
static inline void DrawTile(void* arch, int tile, f32 x, f32 y, int alpha) {
    GXColor2 t;
    GXColor2 c;
    TexH* q = *(TexH**)fn_80006A0C(arch, tile);
    u16 w = q->x2;
    u16 h = q->x0;
    COL1(c);
    q = *(TexH**)fn_80006A0C(arch, tile);
    u16 th, tw;
    tw = q->x2;
    th = q->x0;
    f32 fw = w;
    f32 fh = h;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(arch, tile, &t, 0x11, 0, x, y, x + fw, y + fh, 0.0f, 0.0f, tw, th);
}
static inline void DrawTileSized(void* arch, int tile, f32 x, f32 y, f32 w, f32 h, int alpha) {
    GXColor2 c;
    GXColor2 t;
    COL1(c);
    TexH* q = *(TexH**)fn_80006A0C(arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(arch, tile, &t, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
void fn_8018E6B0(Cfg* c) {
    /*P*/
    int a;
    int t0;
/*E*/
    if (c->x49 != 0) {
        s16 d = 4;
        c->x49--;
        t0 = d - c->x49;
        c->x4a = fn_8017F68C(4, c->x4e, c->x52, t0, d);
        c->x4c = fn_8017F68C(4, c->x50, c->x54, t0, d);
    }
    fn_801BCA5C(-10.0f);
    fn_800712E8(c->x4a + 0x1c, c->x4c + 3, 1);
    fn_801BCA5C(10.0f);
    {
        f32 pi = 3.141592f;
        f32 v = (OSGetTime() / (OS_TIMER_CLOCK / 1000)) % 1500;
        u32 hi = 0xff;
        u32 lo = 0xa2;
        f32 d = (f32)hi - (f32)lo;
        f32 q = v / 1500.0f;
        f32 s = fn_80295940(2.0f * pi * q);
        a = 0.5f * (d * (1.0f + s)) + (f32)lo;
    }
    fn_801BCA5C(-1.0f);
    DrawTile(c->arch, 1, 16.0f, c->x4c + 3, a);
    DrawTileSized(c->arch, 2, 80.0f, c->x4c + 3, 424.0f, 32.0f, a);
    DrawTile(c->arch, 3, 504.0f, c->x4c + 3, a);
    fn_801BCA5C(1.0f);
}
}
