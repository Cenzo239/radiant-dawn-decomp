#include "game/rG_800A3D88/chr.h"
#include "game/rG_800A3D88/u_800AF120.h"

#pragma auto_inline off

/* Battle character (process "E_BUnitActor"): its script and small functions. */
extern "C" {

void fn_800E4904(void*, int, void*);
int fn_80007630(void*, const char*);
int fn_800B4000(Chr*, int, Vec*, int, int);
void fn_800E48AC(void*, f32, f32, f32);
void* fn_80081050(void*, void*);
void fn_8001AA84(void*);

/* Callback of an effect: keeps it under the character while the motion that started it plays. */
struct In { u8 pad[0x18]; u32 m18; f32 m1c, m20, m24; u8 p28[0x9C-0x28]; u32 m9c; u8 pa0[4]; Chr* a4; u8 pa8[8]; void* mb0; };
struct PA { u8 pad[0x30]; In* m30; };
static inline Vec GetNode(Chr* c, const char* nm) {
    Vec b;
    *(u32*)&b.x = 0; *(u32*)&b.y = 0; *(u32*)&b.z = 0;
    int k; if (c->mdl == NULL) k = -1; else { int t = fn_80007630(c->mdl, nm); k = t; } fn_800B4000(c, k, &b, -1, 0);
    return b;
}
void fn_800BA1C0(PA* p) {
    In* n = p->m30;
    Chr* c = n->a4;
    if (c == NULL) return;
    AnimState* st = c->m7c;
    if (n->m18 & 0x80000000) {
        fn_800E4904(p, 3, st);
    } else if (st != n->mb0) {
        n->m9c = 0;
        return;
    }
    Vec a = *(Vec*)&p->m30->m1c;
    const char* nm = "root";
    Vec d = GetNode(c, nm);
    fn_800E48AC(p, d.x, a.y, d.z);
}

struct Eff;

struct ChrE {
    u8 pad[0x30];
    void* mdl;
    u8 pad34[0x3C - 0x34];
    Eff* e[2];
    u8 pad44[0x50 - 0x44];
    u32 flags;
};

void fn_800C0F20(Eff*);

void fn_800BE340(ChrE* c) {
    if (c->mdl != NULL && !(c->flags & 1)) {
        fn_8001AA84(c->mdl);
        for (int i = 0; i < 2; i++) {
            if (c->e[i] != NULL) {
                fn_800C0F20(c->e[i]);
            }
        }
    }
}

/* Draws the model in two passes when it has parts of the second one (m44). */
struct FE { u8 p[0x3C]; int m3c, m40, m44; };
int fn_8001CD78(Mdl*);
void fn_8001B254(Mdl*);
FE* fn_80007F3C(Mdl*);
void fn_80008F54(Mdl*, int);
void fn_800180F0(Mdl*);
#pragma push
#pragma use_lmw_stmw on
void fn_800BE940(Chr* c) {
    if (c->mdl == NULL) return;
    if (c->flags & 1) return;
    FE* f = fn_80007F3C(c->mdl);
    u8 v = ((u8*)c->mdl)[0x82];
    fn_8001CD78(c->mdl);
    fn_8001B254(c->mdl);
    int a = f->m3c;
    int b = f->m40;
    int d = f->m44;
    fn_80008F54(c->mdl, 0x87);
    f->m3c = a;
    f->m40 = b;
    f->m44 = 0;
    fn_800180F0(c->mdl);
    if (d != 0) {
        fn_80008F54(c->mdl, 0x8D);
        f->m3c = 0;
        f->m40 = 0;
        f->m44 = d;
        fn_800180F0(c->mdl);
    }
    f->m3c = a;
    f->m40 = b;
    f->m44 = d;
    fn_80008F54(c->mdl, v);
}
#pragma pop

void* fn_800E4060(void*, void*);
void fn_800BEA14(void*);

struct Spawned {
    u8 pad[0x30];
    struct SpawnedSub* s;
};

struct SpawnedSub {
    u8 pad[0x18];
    u32 flags;
    u8 pad1c[0x9C - 0x1C];
    void (*cb)(void*);
};

struct ChrSpawn {
    u8 pad[0x78];
    struct { u8 pad[0xC]; void* mc; }* m78;
    u8 pad7c[0x98 - 0x7C];
    Spawned* m98;
};

void fn_80081A90(void*);

void fn_800BEBD4(ChrSpawn* c) {
    if (c->m78 != NULL) {
        if (c->m98 != NULL) {
            fn_80081A90(c->m98);
            c->m98 = NULL;
        }
        if (c->m78->mc != NULL) {
            Spawned* s = (Spawned*)fn_800E4060(c->m78->mc, c);
            c->m98 = s;
            s->s->cb = fn_800BEA14;
            fn_800E4904(c->m98, 0, c);
            c->m98->s->flags |= 0x2004;
            c->m98->s->flags &= ~0x8000;
        }
    }
}

void fn_80079210(void*);
void fn_800B2710(Chr*);

struct Blend {
    u32 mode;
    f32 a, b, c, d, e;
};

struct ChrB {
    u8 pad[0x30];
    void* m30;
    void* m34;
    void* m38;
    void* m3c;
    void* m40;
    u8 pad44[0x50 - 0x44];
    u32 flags;
    s8 m54, m55;
    u8 pad56;
    s8 m57;
    u8 pad58[0x78 - 0x58];
    void* m78;
    void* m7c;
    void* m80;
    u8 pad84[0x8C - 0x84];
    Blend* m8c;
    Blend* m90;
    Blend* m94;
    void* m98;
};

void fn_800BED98(ChrB* c) {
    c->flags |= 1;
    fn_800B2710((Chr*)c);
    if (c->m8c != NULL) {
        fn_80079210(c->m8c);
        c->m8c = NULL;
    }
    if (c->m90 != NULL) {
        fn_80079210(c->m90);
        c->m90 = NULL;
    }
    if (c->m94 != NULL) {
        fn_80079210(c->m94);
        c->m94 = NULL;
    }
}

void fn_800BEC84(ChrB* c);

void fn_800BEE18(ChrB* c) {
    fn_800BEC84(c);
}

void fn_800BEE1C() {
}

void fn_800BEE20(ChrB* c) {
    c->flags |= 1;
    fn_800B2710((Chr*)c);
    if (c->m8c != NULL) {
        fn_80079210(c->m8c);
        c->m8c = NULL;
    }
    if (c->m90 != NULL) {
        fn_80079210(c->m90);
        c->m90 = NULL;
    }
    if (c->m94 != NULL) {
        fn_80079210(c->m94);
        c->m94 = NULL;
    }
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80382580[10];
#else
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own */
#pragma readonly_strings on
/* Script of the process that a battle character is. Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_80382580[10] = {
    (void*)0x2003, (void*)"E_BUnitActor",
    (void*)0x641002,                   /* layer 100: the end of the battle ends all its processes (fn_800A99C4) */
    (void*)0x200F, (void*)fn_800BEE18, /* clears it */
    (void*)0x2004, (void*)fn_800BEE20, /* when it ends: releases the model */
    (void*)0x201A, (void*)fn_800BEE1C, /* every frame: nothing, the battle calls fn_800BE3B4 */
    0,
};
#pragma pop
#endif

void* fn_800BEEA0(void* parent) {
    return fn_80081050(lbl_80382580, parent);
}

u32 fn_800BEEB0(Chr* c, u32 m) {
    return c->flags & m;
}

struct S56 {
    u8 pad[0x56];
    u8 m56;
};

void fn_800BEEBC(S56* s) {
    s->m56 = 0;
}

struct Small {
    u8 pad[2];
    s16 m2;
    u8 pad4[4];
    u8 m8;
    u8 pad9[0x14 - 9];
    u32 m14;
};

s16 fn_800BEEC8(Small* s) {
    return s->m2;
}

u8 fn_800BEED0(Small* s) {
    return s->m8;
}

u32 fn_800BEED8(Small* s, int b) {
    return s->m14 & (1 << b);
}

struct S48 {
    u8 pad[0x48];
    u8 m48;
};

void fn_800BEEEC(S48* s, u8 v) {
    s->m48 = v;
}

} // extern "C"
