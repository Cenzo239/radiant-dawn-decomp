#include "game/rG_800A3D88/chr.h"
#include "game/rG_800A3D88/u_800AF120.h"

// Battle character: keeps it inside a range of the x axis, and throws the opponent at the marks of its motion.
extern "C" {
int fn_80007630(Mdl*, const char*);
int fn_800B4000(Chr*, int, Vec*, int, int);
void fn_800B33F4(Chr*, int);
struct Cx { u8 p[0x30]; Mdl* mdl; u8 p34[0x10]; f32 m44; u8 p48[8]; u32 m50; };
static inline int NodeIdx(Chr* c, const char* nm) { if (c->mdl == NULL) return -1; return fn_80007630(c->mdl, nm); }
static inline Vec GetNode(Chr* c, const char* nm) {
    Vec b;
    *(u32*)&b.x = 0; *(u32*)&b.y = 0; *(u32*)&b.z = 0;
    int k; if (c->mdl == NULL) k = -1; else { int t = fn_80007630(c->mdl, nm); k = t; } fn_800B4000(c, k, &b, -1, 0);
    return b;
}
int fn_800B93F8(Chr* c, f32* lo, f32* hi) {
    if (!(((Cx*)c)->m50 & 4)) return 0;
    f32 d = 0.0f;
    const char* nm = "root";
    Vec v = GetNode(c, nm);
    if (v.x < *lo) d = *lo - v.x;
    if (v.x > *hi) d = *hi - v.x;
    if (0.0f != d) {
        ((Cx*)c)->m44 += d;
        fn_800B33F4(c, 0);
        return 1;
    }
    return 0;
}
int fn_80008C98(Mdl*, int);
s16 fn_80008CF0(Mdl*, int);
#if TARGET_PC
FE10_PROTO ptr32<void> fn_800A7460(ChrData*, const char*);
#else
void* fn_800A7460(ChrData*, const char*);
#endif
f32 fn_800A84A4(const char*);
struct Pt { u8 p[0x50]; u32 m50; u8 p54[0x78-0x54]; ChrData* m78; u8 p7c[8]; f32 m84, m88; };
struct C7 { u8 p[0x30]; Mdl* mdl; u8 p34[0x80-0x34]; Pt* m80; };
static inline int Mov(C7* c, int k) { if (c->mdl == NULL) return 0; return fn_80008C98(c->mdl, k); }
static inline int Frm(C7* c, int k) { if (c->mdl == NULL) return -1; return fn_80008CF0(c->mdl, k); }
static inline void SetLaunch(Pt* p, int v) {
    if (p->m78 != NULL && fn_800A7460(p->m78, STR_HEAVY) == NULL) {
        p->m84 = (f32)v * fn_800A84A4(STR_LAUNCH_RATE) / 10000.0f;
        p->m50 |= 0x200;
    }
}
static inline void SetPush(Pt* p, int v) {
    if (p->m78 != NULL && fn_800A7460(p->m78, STR_FIXED) == NULL) {
        p->m88 = (f32)v * fn_800A84A4(STR_PUSH_RATE) / 10000.0f;
        p->m50 |= 0x400;
    }
}
int fn_800B7F98(C7* c) {
    int r;

    if (c->m80 == NULL) return 0;
    r = 0;
    if (Mov(c, 0x3F)) {
        SetLaunch(c->m80, Frm(c, 0x3F));
        r = 1;
    }
    if (Mov(c, 0x40)) {
        SetPush(c->m80, Frm(c, 0x40));
        r = 1;
    }
    return r;
}
}
