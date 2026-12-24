#include "game/rG_800A3D88/chr.h"

#pragma pool_strings on
#pragma readonly_strings on

// Battle scene: its two processes and the function that starts it.
extern "C" {
struct ES { u8 p[0x30]; u8 m30; };
struct BC { u8 p[0x30]; ES* m30; u8 p34[8]; Chr* e[2]; u8 p44[9]; u8 m4d; u8 m4e; u8 m4f; int m50; };
struct GS { u8 p[0x30]; BC* m30; };
void fn_800A9A74(BC*);
int fn_800BD280(Chr*);
void fn_800BA2C8(Chr*);
void* fn_8028C1A0(f32);
void fn_800BE340(Chr*);
void fn_800BE2BC(Chr*);
void fn_80010788(int, int, void*, void*);
void fn_800AA360(u8);
void fn_800AA400();
void fn_80176A34(int);
f32 fn_800A84A4(const char*);
#pragma use_lmw_stmw on
static inline Chr* AtQ(BC* q, int i) { if (i < 0) return NULL; return q->e[0]; }
#define ADV(q) (q = (BC*)((u8*)q + 4))
void fn_800A91C0() {
}
void fn_800A91C4(GS* g) {
    int n2;
    int i3;
    int i4;
    int i5;
    int i2;
    int i1;
    void* p;
    int n3;
    BC* q2;
    BC* b3;
    BC* b2;
    BC* b1;
    BC* q4;

    fn_800A9A74(g->m30);
    b1 = g->m30;
    if (b1->m30 != NULL && b1->m30->m30 != 0) {
        for (i1 = 0; i1 < 2; i1++, ADV(b1)) {
            if (fn_800BD280(AtQ(b1, i1))) fn_800BA2C8(AtQ(b1, i1));
        }
    }
    b2 = g->m30;
    n2 = 0;
    for (q2 = b2, i2 = 0; i2 < 2; i2++, ADV(q2)) {
        if (fn_800BD280(AtQ(q2, i2))) n2++;
    }
    if (n2 != 0 && b2->m4e != 0) {
        p = fn_8028C1A0(fn_800A84A4("\x97\xD6\x8A\x73\x82\xCC\x94\x5A\x82\xB3")); /* "outline density" */
        if (p != NULL) {
            for (i3 = 0; i3 < 2; i3++, ADV(b2)) fn_800BE340(AtQ(b2, i3));
            fn_80010788(2, 0x88, fn_800AA360, p);
        }
    }
    b3 = g->m30;
    if (b3->m4d != 0) {
        q4 = b3;
        n3 = 0;
        for (i4 = 0; i4 < 2; i4++, ADV(q4)) {
            if (fn_800BD280(AtQ(q4, i4))) n3++;
        }
        if (n3 != 0) {
            fn_80010788(3, 0x87, fn_800AA400, b3);
            for (i5 = 0; i5 < 2; i5++, ADV(b3)) fn_800BE2BC(AtQ(b3, i5));
            fn_80176A34(0x87);
        }
    }
}

#pragma use_lmw_stmw off
void fn_800A8660();
#if TARGET_PC
FE10_PROTO void* fn_800A6490(p32arg);
FE10_PROTO void* fn_800AAD1C(p32arg);
FE10_PROTO void* fn_800AF104(p32arg);
FE10_PROTO void* fn_80081050(void*, p32arg);
#else
void* fn_800A6490(int);
void* fn_800AAD1C(int);
void* fn_800AF104(int);
void* fn_80081050(void*, int);
#endif
struct EA { u8 p[0x54]; s8 m54, m55; };
#if TARGET_PC
FE10_PROTO Chr* fn_800BEEA0(p32arg);
#else
Chr* fn_800BEEA0(int);
#endif
void fn_800A4B30(void*, int, Chr*);
void fn_800A95F4(void*);
int fn_8030585C(int, int, int, int, int);
void fn_80020E7C(int);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803821B0[], lbl_803821C8[];
#else
#pragma push
#pragma pool_strings off /* the name of a process is an object of its own */
#pragma readonly_strings on
/* Scripts of the two processes that run the battle scene, before and after the characters; m30 of each is the scene.
 * Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_803821B0[6] = {
    (void*)0x2003, (void*)"E_BMainFront",
    (void*)0x641002,                   /* layer 100: the end of the battle ends all its processes (fn_800A99C4) */
    (void*)0x201A, (void*)fn_800A91C0, /* every frame: nothing left to do */
    0,
};
void* lbl_803821C8[6] = {
    (void*)0x2003, (void*)"E_BMainLater",
    (void*)0x641002,
    (void*)0x201A, (void*)fn_800A91C4, /* every frame: moves both characters, queues what is drawn after them */
    0,
};
#pragma pop
#endif
struct B9 { u8 p[0x30]; void* m30; void* m34; void* m38; EA* e[2]; void* m44; int m48; u8 m4c, m4d, m4e, m4f; int m50; };
struct PE { u8 p[0x30]; B9* m30; };
static inline EA* EAt(B9* b, int i) { if (i < 0) return NULL; return b->e[i]; }
void fn_800A947C(B9* b) {
    fn_800A8660();
    b->m44 = fn_800A6490(4);
    b->m30 = fn_800AAD1C(4);
    b->m34 = fn_800AF104(4);
    b->m38 = fn_800AF104(4);
    ((PE*)fn_80081050(lbl_803821B0, 3))->m30 = b;
    for (int i = 0; i < 2; i++) {
        b->e[i] = (EA*)fn_800BEEA0(3);
        EAt(b, i)->m54 = i;
        EAt(b, i)->m55 = i;
        fn_800A4B30(b->m44, i, (Chr*)EAt(b, i));
    }
    ((PE*)fn_80081050(lbl_803821C8, 3))->m30 = b;
    fn_800A95F4(b);
    b->m4c = 1;
    b->m4d = 1;
    b->m48 = 0;
    b->m4e = 1;
    b->m4f = 100;
    b->m50 = 0;
    int s0 = fn_8030585C(0x260, 0x1C0, 6, 0, 0);
    int s1 = fn_8030585C(0x260, 0x1C0, 0x28, 0, 0);
    fn_80020E7C(s0 + s1);
}
}
