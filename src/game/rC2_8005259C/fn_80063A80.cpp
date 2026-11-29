/* fn_80063A80: exact (round m34). The body is an inline that reads `a` itself (an inline local, coloured after the sweep's constants and buffer pointer) and the loop counter is the function's own local shared by reference (coloured with the own locals, right after k). */
/* Chapter grades: letters A..E as 0x41..0x45. */
#include "game/rC2_8005259C/base.h"
#pragma auto_inline off
struct CKind { u8 pad[8]; u8 b8; };
struct UX { u8 pad[0xec]; void* ec; u8 pf0[4]; CKind* f4; u8 pf8[0x10]; u64 flags; u8 p[0x386 - 0x110]; u16 h386; u8 pe[0x3f0 - 0x388]; };
struct ChapD { u8 pad[0x8f]; u8 b8f; u8 p90[0x14]; void* a4; u8 a8; u8 a9; u8 aa; u8 ab; u8 pac[4]; u8 b0, b1, b2, b3; };
struct GS { u8 pad[0x10]; u8 b10; u8 p11; s16 h12; };
extern "C" {
extern UX* lbl_804CB810;
extern GS lbl_803CAB38;
ChapD* fn_8010B094(u8);
void fn_8010E41C(void*, int);
u8 fn_80063568(GS*);
void* fn_8010B180(u8);
void fn_8011FF10(UX*, u8);
UX* fn_8012CE54(void*);
}
static inline UX* unitAt(u8 id) {
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
static inline void sweep(u8 k, u8* p, int& i) {
    for (i = 1; i <= 0xfe; i++) {
        UX* u = unitAt(i);
        if (u->ec && p[u->f4->b8]) {
            switch (u->f4->b8) {
            case 0:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
                fn_8011FF10(u, k);
                u->flags &= ~0x100ULL;
                break;
            }
        }
    }
}
static inline void body(ChapD* c, u8 k, int& i) {
        void* a = c->a4;
        void* r = fn_8010B180(k);
        if (k && a && r) {
            u8 buf[0x10];
            fn_8010E41C(buf, 5);
            sweep(k, buf, i);
            {
                UX* x = fn_8012CE54(a);
                if (x) {
                    *(u32*)&((u8*)x)[0x10c] |= 0x100;
                }
            }
        }
}
#pragma use_lmw_stmw on
extern "C" void fn_80063A80(void) {
    u8 k; int i;
    ChapD* c = fn_8010B094(lbl_803CAB38.b10);
    if (c) {
        k = c->b8f;
        body(c, k, i);
    }
}
