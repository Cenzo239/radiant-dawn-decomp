/* fn_8004A55C: reads the unit's command state (lbl_803CA870) back from a save. It is a link unit of its own, so it
   does not stay in fn_80048260.cpp: the process scripts defined there belong to the unit 0x8004564C only. */
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
void* fn_8024BCA0(void);
u32 fn_8008A1A0(void*);
u32 fn_8008A1DC(void*);
void fn_8008A43C(void*, int, void*);
extern u8* lbl_804CB810;

static inline Unit* unitAt(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}

struct Saved {
    Unit* a;
    Unit* b;
    u8 pad8[4];
    u8 c[11];
    u8 d;
    u32 e;
    u32 f;
    u8 pad20[8];
    u8 g;
};

void fn_8004A55C(Saved* s, void* r) {
    u8* h = (u8*)fn_8024BCA0();
    u8 id;
    id = fn_8008A1A0(r);
    if (id) s->a = unitAt(id); else s->a = 0;
    id = fn_8008A1A0(r);
    if (id) s->b = unitAt(id); else s->b = 0;
    s->c[0] = fn_8008A1A0(r);
    s->c[1] = fn_8008A1A0(r);
    s->c[2] = fn_8008A1A0(r);
    s->c[3] = fn_8008A1A0(r);
    s->c[4] = fn_8008A1A0(r);
    s->c[5] = fn_8008A1A0(r);
    s->c[6] = fn_8008A1A0(r);
    s->c[7] = fn_8008A1A0(r);
    s->c[8] = fn_8008A1A0(r);
    s->c[9] = fn_8008A1A0(r);
    s->c[10] = fn_8008A1A0(r);
    fn_8008A43C(r, 1, &s->d);
    if (*(u32*)(h + 0xc) < 10) {
        s->e = fn_8008A1DC(r);
        s->f = fn_8008A1DC(r);
    } else {
        fn_8008A43C(r, 0x10, &s->e);
    }
    fn_8008A43C(r, 1, &s->g);
}
}
