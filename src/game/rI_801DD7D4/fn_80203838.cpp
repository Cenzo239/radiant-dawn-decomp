/* Functions of the unit 802020AC-80205584 that need the string pool lbl_8036FBC0. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {
extern char lbl_8036FBC0[];
extern VO0N* lbl_804CB5B8;
extern char lbl_8041EB20[];
void fn_801E495C(void*, void*, void*, int);
void fn_801E5734(void*, void*);
void* fn_801E5640(void*, int, int);
int fn_801A2224(void*);
void fn_8020291C(void*);
void fn_80083DC4(void*, int);
void fn_80083B78(void*);
void fn_80253EE4(const char*, f32);
#if TARGET_PC
FE10_PROTO void fn_8014C2AC(p32arg);
#else
void fn_8014C2AC(int);
#endif
typedef struct K { u8 pad[8]; s16 x8, xa; u8 pad_c[0x24 - 0xc]; u8 x24; } K;
K* fn_801E041C(const char*, const char*);
void fn_800D5448(void*, void*, int);
typedef struct Pt { s16 x, y; } Pt;
typedef struct LMH { u8 pad[0x64]; const char* x64; } LMH;
#define setHelp(o, e) { \
    const char* s = e; \
    LMH* p = (LMH*)fn_801E5640(o, -0x1000, 0); \
    if (p != NULL) { \
        p->x64 = s; \
    } \
}
typedef struct Msg { u8 pad[0x18]; int x18; u8 pad1c[0x2c - 0x1c]; const char* x2c; u8 pad30[0x3c - 0x30]; const char* x3c; } Msg;
typedef struct Sc { u8 pad[0x40]; void* x40; u8 pad44[4]; Msg* x48; } Sc;

void fn_80203838(Sc* o) {
    const char* base = lbl_8036FBC0;
    K* w = fn_801E041C(base + 0x44, base + 0x4d);
    w->x8 = 0x180;
    w->xa = 0x1b;
    w->x24 = 1;
    fn_800D5448(w, o, 0);
    setHelp(o, o->x48->x2c);
}

typedef struct LW { void* vt; int rc; s16 x8; s16 xa, xc; u8 pad[0x28 - 0xe]; s16 x28; u8 pad2a[0x70 - 0x2a]; int x70; } LW;

void fn_80203F80(Sc* o) {
    LW* w = (LW*)fn_801E5640(o, 1, 0);
    if (inputBlocked()) {
        return;
    }
    if ((lbl_804CB5B8->v48() & 0x1c00) && !fn_801A2224(lbl_8041EB20)) {
        s16 y = w->xc;
        Pt p;
        p.x = 0x12c;
        p.y = y;
        fn_801E495C(o, w, &p, 0);
        fn_8020291C(o);
        fn_80083DC4(o, 5);
        fn_80253EE4(lbl_8036FBC0 + 0x34, 0.0f);
    }
}

void fn_80204064(Sc* o) {
    fn_801E5734(o, fn_801E5640(o, -0x1000, 0));
    if (inputBlocked()) {
        return;
    }
    if (lbl_804CB5B8->v48() & 0xc00) {
        fn_801E5734(o, o->x40);
        fn_8014C2AC(o->x48->x18);
        fn_80253EE4(lbl_8036FBC0 + 0x58, 0.0f);
        fn_80083B78(o);
    }
}

void fn_80204174(void* o) {
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xc00)) {
        fn_80253EE4(lbl_8036FBC0 + 0x58, 0.0f);
        fn_80083B78(o);
    }
}

class T;
typedef void (T::*PFn)(void*, int, int);
typedef struct Bp { u8 pad[0x3c]; T* x3c; int x40; PFn x44; } Bp;
#define SEL(fn, mx, snd) \
void fn(Bp* o, void* a) { \
    u32 k; \
    int cur; \
    int n; \
    if (inputBlocked()) { \
        return; \
    } \
    k = lbl_804CB5B8->v3C(); \
    lbl_804CB5B8->v48(); \
    cur = o->x40; \
    if (k & 0x100001) { \
        n = cur - 1; \
        if (cur == 0) { \
            n = mx; \
        } \
        if (cur != n) { \
            if (o->x3c != NULL && o->x44 != NULL) { \
                (o->x3c->*o->x44)(a, n, 1); \
            } \
            fn_80253EE4(snd, 0.0f); \
        } \
    } else if (k & 0x200002) { \
        n = cur + 1; \
        if (cur == mx) { \
            n = 0; \
        } \
        if (cur != n) { \
            if (o->x3c != NULL && o->x44 != NULL) { \
                (o->x3c->*o->x44)(a, n, 2); \
            } \
            fn_80253EE4(snd, 0.0f); \
        } \
    } \
}
SEL(fn_8020540C, 7, lbl_8036FBC0 + 0xa5)

} // extern "C"
