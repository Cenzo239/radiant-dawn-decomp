#include "game/rG_800A3D88/chr.h"
#include "game/rG_800A3D88/u_800AF120.h"

// Battle character: starts the process that flashes its tint while it attacks.
extern "C" {
struct C4 { u8 r, g, b, a; };
struct Pk { u8 p[0x30]; Chr* m30; C4 m34; C4 m38; int m3c; int m40; };
Pk* fn_80081050(void*, Chr*);
f32 fn_800A84A4(const char*);
extern void* lbl_80382508[11]; /* script of the tint process (fn_800AF12C.cpp) */
static inline C4 MCol(Chr* c) { C4 a; if (c->mdl == NULL) { *(u32*)&a = 0; } else { a = *(C4*)((u8*)c->mdl + 8); } return a; }
void fn_800BCF10(Chr* c) {
    int n = fn_800A84A4(STR_FLASH_TIME);
    if (n != 0) {
        C4 col = {0xC0, 0xC0, 0xC0, 0xFF};
        C4 t;
        C4 a;
        Pk* p = fn_80081050(lbl_80382508, c);
        p->m30 = c;
        p->m3c = 1;
        if (c->mdl == NULL) { *(u32*)&t = 0; } else { t = *(C4*)((u8*)c->mdl + 8); }
        *(u32*)&a = *(u32*)&t;
        p->m34 = a;
        p->m38 = col;
        p->m40 = n;
    }
}
}
