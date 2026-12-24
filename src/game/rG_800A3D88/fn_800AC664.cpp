// The two "last hit" blocks have their own locals and the argument is a cast copy, so all saved registers follow the
// declaration order: hp1, hp2, p, then the long-lived locals of each block, then the short-lived ones.
#include "game/rG_800A3D88/chr.h"
#include "game/rG_800A3D88/u_800AAD38.h"

// Battle scene controller: one state of the attack sequence.
extern "C" {
struct Sc { u8 m0; u8 m1; s16 m2; u8 p4[4]; u8 m8, m9; u8 pA; u8 mB; u8 mC; u8 pD; u16 mE[1]; };
struct UP { u8 p[6]; s16 m6; u8 p8[2]; s16 mA; };
struct Ch { u8 pad[0x54]; s8 m54; s8 m55; };
/* HP bar with a tween from m50 to m52, timer m54 of m58. */
struct Gg { u8 pad[0x50]; s16 from; s16 to; u32 t; u32 n; };
struct Bat {
    u8 p[0x44];
    void* m44;
    u8 p48[0x5C - 0x48];
    Gg* m5c[2];
    u8 p64[0x69 - 0x64];
    s8 m69;
    u8 m6a, m6b, m6c;
    u8 p6d[3];
    Ch* m70;
    Ch* m74;
    s8 m78;
    u8 p79[0x83 - 0x79];
    u8 m83; u8 m84; u8 m85;
    Sc* m88;
};
void fn_800B8810(Ch*);
int fn_800B6570(Ch*, u16*);
int fn_800BBE94(Ch*, Sc*, u16);
int fn_800BBB1C(Ch*, Sc*);
void fn_800A614C(void*, int);
f32 fn_800A84A4(const char*);
int fn_800B8154(Ch*);
int fn_800A5F08(void*, Ch*, int);
void fn_800A4B00(void*, Ch*);
void fn_800A47AC(void*, int);
int fn_801CFCE0(Sc*);
void fn_800B7F98(Ch*);
int fn_800B5DF0(Ch*, u16*);
int fn_800B61B0(Ch*, u16*);
int fn_801CFC58(Sc*);
int fn_801CFC0C(Sc*);
UP* fn_801D0784(Sc*, int);
f32 fn_8017F68C(int, f32, f32, f32, f32);
int fn_8028DB44(int);
u32 fn_8028C1A0(f32);
void fn_800BCF10(Ch*);
struct W3 { u32 a, b, c; };
void fn_800B38F0(W3*, Ch*, int);
void fn_800B377C(Vec*, Ch*, int);
void fn_800EE61C(W3*, int, Bat*);
void fn_800EE1BC(W3*, Bat*);
void fn_800AD068(Bat*, Ch*, Ch*, u16);
void fn_800AD740(Bat*, Ch*, Ch*);
int fn_801D04E4(void*);
int fn_800B1B48(Ch*, int, int, u16, int);
void fn_800BD024(Ch*, const char*);
int fn_801CFE78(Sc*, u16);
void fn_800AADBC(Bat*, u16);
void fn_802549C4(const char*, Vec*, f32);
int fn_800AD954(Bat*);
int fn_801D02FC(Sc*);
void fn_80083DC4(void*, int);
static inline BOOL IsLow(Bat* b) {
    switch (b->m78) {
    case 0: case 2: return 1;
    case 1: default: return 0;
    }
}
static inline int GgCur(Gg* g) {
    if (g->t == 0) return g->from;
    if (g->t == g->n) return g->to;
    return (int)fn_8017F68C(0, g->from, g->to, g->t, g->n);
}
static inline void Gg_Set(Gg* g, int hp) {
    f32 f = fn_8028DB44(hp - (s16)GgCur(g)) * 0x30;
    g->from = GgCur(g);
    g->to = hp;
    g->t = 0;
    g->n = fn_8028C1A0(f / 16.666666f);
}
/* One aggregate, because the temporaries sit in the reverse of the order this compiler gives them. */
struct FAC664 { u16 out; W3 a0, r0; Vec a1, r1; W3 a2, r2, a3, r3; };
int fn_800AC664(void* arg) {
    int hp1;
    int hp2;
    Bat* p;
    Ch* c1;
    int d1;
    Gg* g1;
    Gg* g2;
    Ch* c2;
    int d2;
    int k1;
    int sl1;
    int sl2;
    int k2;
    u16 id;
    Ch* u;
    int i;
    int o;
    FAC664 f;
    p = (Bat*)arg;
    f.out = 0;
    fn_800B8810(p->m70);
    if (fn_800B6570(p->m70, &f.out)) {
        if (fn_800BBE94(p->m70, p->m88, f.out)) {
            fn_800A614C(p->m44, fn_800BBB1C(p->m70, p->m88));
        }
        if ((s8)p->m88->m1 == 4) {
            p->m6c = (int)fn_800A84A4(STR_SHOT_CAM_DELAY);
        }
    }
    if (fn_800B8154(p->m70)) {
        if (IsLow(p)) {
            p->m6c = 0;
        } else {
            p->m6c = (int)fn_800A84A4(STR_SHOT_CAM_DELAY);
        }
    }
    if (p->m6c != 0 && (u8)--p->m6c == 0) {
        if (!fn_800A5F08(p->m44, p->m74, p->m69)) {
            fn_800A4B00(p->m44, p->m74);
            fn_800A47AC(p->m44, 0);
        }
    }
    switch (p->m88->m2) {
    case 0x6E:
    case 0x6F:
        if (!fn_801CFCE0(p->m88)) fn_800B7F98(p->m70);
        if (fn_800B5DF0(p->m70, &f.out)) {
            if (fn_801CFC58(p->m88)) {
                if (p->m6b == p->m6a) {
                    c1 = p->m70;
                    k1 = c1->m55;
                    sl1 = c1->m54;
                    fn_801D0784(p->m88, k1);
                    hp1 = fn_801D0784(p->m88, k1)->mA;
                    fn_801D0784(p->m88, k1)->m6 = hp1;
                    if (p->m83 != 0) {
                        g1 = p->m5c[sl1];
                        d1 = hp1 - g1->to;
                        if (d1 != 0) {
                            Gg_Set(g1, hp1);
                            fn_800BCF10(c1);
                            fn_800B38F0(&f.r3, c1, -1);
                            f.a3 = f.r3;
                            fn_800EE61C(&f.a3, d1, p);
                        }
                    }
                } else {
                    fn_800AD068(p, p->m70, p->m74, f.out);
                }
            } else if (fn_801CFCE0(p->m88)) {
                fn_800AD740(p, p->m70, p->m74);
            } else {
                fn_800AD068(p, p->m70, p->m74, f.out);
                if (p->m6b == p->m6a && fn_801CFC0C(p->m88)) {
                    c2 = p->m70;
                    k2 = c2->m55;
                    sl2 = c2->m54;
                    fn_801D0784(p->m88, k2);
                    hp2 = fn_801D0784(p->m88, k2)->mA;
                    fn_801D0784(p->m88, k2)->m6 = hp2;
                    if (p->m83 != 0) {
                        g2 = p->m5c[sl2];
                        d2 = hp2 - g2->to;
                        if (d2 != 0) {
                            Gg_Set(g2, hp2);
                            fn_800BCF10(c2);
                            fn_800B38F0(&f.r2, c2, -1);
                            f.a2 = f.r2;
                            fn_800EE61C(&f.a2, d2, p);
                        }
                    }
                }
            }
        }
        break;
    case 0x70:
        if (p->m84 != 0) {
            if (fn_801D04E4(p->m88)) {
                if (fn_800B61B0(p->m70, &f.out)) fn_800AD740(p, p->m70, p->m74);
            } else {
                if (fn_800B5DF0(p->m70, &f.out)) fn_800AD740(p, p->m70, p->m74);
            }
        } else {
            if (fn_800B61B0(p->m70, &f.out)) {
                u = p->m74;
                p->m6b++;
                if (fn_800B1B48(u, p->m69, -1, 0xFFFF, -1)) {
                    fn_800BD024(u, STR_STANCE);
                }
                if (p->m6b == p->m6a) {
                    for (i = 0, o = 0; i < p->m88->mC; o += 2, i++) {
                        id = *(u16*)((u8*)p->m88->mE + o);
                        if (fn_801CFE78(p->m88, id)) fn_800AADBC(p, id);
                    }
                    if (p->m83 != 0) {
                        fn_800B38F0(&f.r0, u, -1);
                        f.a0 = f.r0;
                        fn_800EE1BC(&f.a0, p);
                    }
                }
                fn_800B377C(&f.r1, u, -1);
                f.a1 = f.r1;
                fn_802549C4("SFX_BTL_MISS1", &f.a1, 0.0f);
            }
        }
        break;
    }
    if (fn_800AD954(p)) {
        switch (fn_801D02FC(p->m88)) {
        case 0x28:
            fn_80083DC4(p, 9);
            break;
        default:
            return 0;
        }
    }
    return 1;
}
}
