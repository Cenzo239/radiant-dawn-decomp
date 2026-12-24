#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void* fn_80079150(u32);

class V3x { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(int); };
void fn_802135E0(V3x* o, int a) {
    o->v34();
    o->v3C(a);
}

#if TARGET_PC
FE10_PROTO void fn_801E17FC(void*, ptr32<const void>);
#else
void fn_801E17FC(void*, void*);
#endif
int fn_8012EA2C(void*, int);
u8 fn_8012E830(void*);
void* fn_8012E854(void*, int);
void* fn_8012E3A4(void*);
void fn_8007E154(void);
void fn_8007E720(f32);
#if TARGET_PC
FE10_PROTO void fn_8007E174(p32arg, u32);
#else
void fn_8007E174(int, u32);
#endif
void fn_8007E164(void);
int fn_800CB0FC(f32, int);
void fn_800800D4(int);
void fn_80176F7C(int, int, int, int, int);
void fn_80080308(void);
void fn_801D9064(int, int, int);
void fn_801E40B0(void*, int);
void* fn_801E5640(void*, int, int);
void fn_801E5448(void*, void*);
void fn_801E5734(void*, void*);
void fn_801E459C(void*, void*, void*, int);
void* fn_801E7A28(void*);
int fn_80058718(void);
int fn_8002460C(void);

extern void* lbl_8038C294[];
extern char lbl_803712F8[];

struct W {
    void* vt;
    int rc;
    s16 id;
    s16 x0, y0, x1, y1;
    s16 ix0, iy0, ix1, iy1;
    u8 pad1a[4];
    s16 tx, ty;
    u8 c[4];
    u8 pad26[0x12];
    u32 flags;
};

#pragma use_lmw_stmw off
class V18 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); };
void fn_8021363C(V18* o, void* a) {
    s16 n;
    s16 h;
    int i;
    s16 y;
    void* t;
    s16 x;
    W* w = (W*)o;
    fn_801E17FC(o, a);
    o->v18(a);
    t = *(void**)((u8*)o + 0x50);
    if (t != NULL) {
        n = 0;
        for (i = 0; i < fn_8012E830(t); i++) {
            if (fn_8012EA2C(t, i) != 0) {
                n++;
            }
        }
        fn_8007E154();
        fn_8007E720(-1.0f);
        fn_8007E174(0, (u16)(w->flags | 3));
        fn_8007E164();
        x = w->tx + (s16)(w->ix1 - w->ix0);
        y = w->ty;
        h = w->iy1 - w->iy0;
        y += (h - fn_800CB0FC(1.0f, -1)) >> 1;
        fn_800800D4(5);
        fn_80176F7C(x, y, 0, 0, n);
        fn_80080308();
    }
}

void fn_8021376C(VO0* o) {
    o->v14();
    fn_801D9064(0, 0, 0x10);
    fn_801D9064(0x90, 0, 0x10);
}

struct P44 { u8 pad[0x44]; void* vt; };
static inline void m44dtor(P44* p) {
    VO0N* m = (VO0N*)((u32)p + 0x44);
    if (m != NULL) {
        if (m != NULL) {
            p->vt = lbl_8038C294;
            m->v10();
        }
    }
}

void* fn_8021395C(void* p, int del) {
    if (p != NULL) {
        m44dtor((P44*)p);
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void* fn_802139D8(void* p, int del) {
    if (p != NULL) {
        if (p != NULL) {
            m44dtor((P44*)p);
        }
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

#define FREE_FN(name) \
void* name(void* p, int del) { \
    if (p != NULL && del > 0) { \
        fn_80079210(p); \
    } \
    return p; \
}
FREE_FN(fn_80213A58)
FREE_FN(fn_80213A98)

static inline s16 wW(W* w) { return w->x1 - w->x0; }
static inline s16 wH(W* w) { return w->y1 - w->y0; }
static inline s16 wH2(W* w) { s16 a = w->y0; s16 b = w->y1; return b - a; }
static inline void setI(W* w, s16 a, s16 b, s16 c, s16 d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
static inline void setI2(W* w, int a, int b, int c, int d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
void fn_80213AE0(W* w) { setI2(w, 0, 0, wW(w), wH(w)); }
void fn_80213B10(W* w) { setI(w, 0x20, 0, wW(w) - 0x20, wH(w)); }
}
