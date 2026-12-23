#include "game/rA_800068A0/types.h"

typedef struct Vec { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define GXFIFO_F32 (*(volatile f32*)0xCC008000)
#define GXFIFO_U8 (*(volatile u8*)0xCC008000)

typedef struct Part {
    Vec p;         /* 0x00 */
    Vec v;         /* 0x0C */
    f32 age;       /* 0x18 */
    f32 x1C;
    f32 size;      /* 0x20 */
    u8 pad24[8];
    u8 r, g, b, a; /* 0x2C */
    u8 pad30[0x1C];
} Part;

typedef struct Seg {
    u8 pad0[6];
    u16 flags;    /* 0x06 */
    u8 pad8[2];
    s16 mat;      /* 0x0A */
    u8 padC[4];
    s16 x10, x12, x14; /* 0x10, fixed point, 6 fraction bits */
    u8 pad16[6];
    u16 node;     /* 0x1C */
    u16 count;    /* 0x1E */
    s16 s20, s22; /* unused here */
    u8 pad24[0x10];
} Seg;

typedef struct NodeF {
    u8 pad[0xC];
    u32 flags;
} NodeF;

extern void* fn_80007EE4(void*);
extern void fn_80021B68(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_80021C34(u8);
extern void fn_80021BF4(u8);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021EF8(int, int);
extern void* fn_8000FB88(void);
extern void fn_80307E48(void*, int);
extern void fn_80021784(int);
extern void* fn_8000F3D4(void*, u16);
extern void fn_80016368(Seg* s, const NodeF* n, Mtx src, Mtx out);
extern void fn_8001E6D0(const Mtx, Mtx);
extern void fn_80304538(u8, int);
extern void fn_80312DB4(const Mtx, const void*, void*);
extern void fn_80304314(int, int, int);

static inline void gxPos3(f32 x, f32 y, f32 z) {
    GXFIFO_F32 = x;
    GXFIFO_F32 = y;
    GXFIFO_F32 = z;
}
static inline void gxCol4(u8 r, u8 g, u8 b, u8 a) {
    GXFIFO_U8 = r;
    GXFIFO_U8 = g;
    GXFIFO_U8 = b;
    GXFIFO_U8 = a;
}
static inline f32 fx6f(s16 v) { return 0.015625f * v; }

/* drawLineParticles: one GX line per live particle, from its position back
 * along its velocity. */
void fn_80017344(void* a, Seg* s, Part* p) {
    void* res = fn_80007EE4(a);
    Mtx mv;
    Mtx rot;
    Vec w;
    Vec v;
    f32 k;
    f32 x12; /* never read; its conversion still takes a stack temporary */
    int n;
    int i;
    fn_80021B68(0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80021C34(0);
    fn_80021BF4(1);
    fn_80021CB4(0, 0xFF, 0xFF, 4);
    fn_80021EF8(0, 4);
    k = fx6f(s->x14);
    x12 = fx6f(s->x12);
    n = fx6f(s->x10);
    if (n > 0x28) {
        n = 0x28;
    }
    fn_80307E48(fn_8000FB88(), 0);
    fn_80021784(0);
    fn_80016368(s, fn_8000F3D4(res, s->node), mv, mv);
    fn_8001E6D0(mv, rot);
    fn_80304538(6.0f * n, 0);
    for (i = 0; i < s->count; i++, p++) {
        if (!(p->age < 0.0f) && p->a != 0) {
            fn_80312DB4(mv, p, &w);
            fn_80312DB4(rot, &p->v, &v);
            fn_80304314(0xA8, 0, 2);
            gxPos3(w.x, w.y, w.z);
            gxCol4(p->r, p->g, p->b, p->a);
            gxPos3(w.x - v.x * p->size, w.y - v.y * p->size, w.z - v.z * p->size);
            gxCol4(p->r, p->g, p->b, p->a * k);
        }
    }
}
