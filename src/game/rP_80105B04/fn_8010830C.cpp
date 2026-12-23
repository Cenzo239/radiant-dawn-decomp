/* fn_8010830C: draws an item model tinted with the colour of its slot (or a
   pulsing red when there is no slot). Names guessed. The colour lookup is
   fn_80108678 inlined, itself recursive with fn_80108774; it is unfolded by
   hand here (C0..C5). A default colour's stack slot depends on the inline
   depth it is created at, hence the small Def1..Def4 wrappers. */
#include "game/rP_80105B04/rp.h"
struct Color { u8 r, g, b, a; };
struct CS { u8* item; u8 uses; u8 f80 : 1; u8 f40 : 1; u8 f20 : 1; u8 f10 : 1; u8 f08 : 1; u8 f04 : 1; u8 f02 : 1; u8 f01 : 1; char name[0x18]; s8 mt, hit, crt, wt; Color col; };
struct GObj { u8 pad[8]; Color col; u8 padc[0x88 - 0xc]; CS* slot; };
struct Mat { u8 pad[6]; u8 x6; };
extern "C" {
extern Color lbl_804CDC08;
const Color* fn_80108678(CS* s);
int fn_80011E28();
void fn_80013C54(GObj*, int, void*, Mat*, void*);
void fn_80021CB4(int, int, int, int);
void fn_80021EF8(int, int);
void fn_800140A0(GObj*, void*);
void fn_80013CF0(GObj*, void*, Mat*);
void fn_800125A8(GObj*, int, void*, Mat*);
f32 fn_8001EF44(int, int, f32, f32);
s64 OSGetTime(void);
extern u32 __OSBusClock : 0x800000F8;
#pragma auto_inline off
static inline const Color* Def1() { Color t = lbl_804CDC08; return &t; }
static inline const Color* Def2() { return Def1(); }
static inline const Color* Def3() { return Def2(); }
static inline const Color* Def4() { return Def3(); }
static inline const Color* C5(CS* s) {
    if (s->f20) { if (s->f20) return &s->col; return fn_80108678(s); }
    { Color t = lbl_804CDC08; return &t; }
}
static inline const Color* C4(CS* s) {
    if (s->f20) { if (s->f20) return &s->col; return C5(s); }
    return Def1();
}
static inline const Color* C3(CS* s) {
    if (s->f20) { if (s->f20) return &s->col; return C4(s); }
    { Color t = lbl_804CDC08; return &t; }
}
static inline const Color* C2(CS* s) {
    if (s->f20) { if (s->f20) return &s->col; return C3(s); }
    return Def2();
}
static inline const Color* C1(CS* s) {
    if (s->f20) { if (s->f20) return &s->col; return C2(s); }
    return Def2();
}
static inline const Color* C0(CS* s) {
    if (s->f20) { if (s->f20) return &s->col; return C1(s); }
    return Def4();
}

void fn_8010830C(GObj* o, void* a, Mat* m, void* d) {
    CS* s = o->slot;
    if (m->x6 != 0) {
        fn_80013C54(o, 0, a, m, d);
    } else {
        int t = fn_80011E28();
        fn_80021CB4(t, 0xff, 0xff, 4);
        fn_80021EF8(t, 4);
    }
    Color c = { 0x80, 0x80, 0x80, 0xff };
    if (s != NULL) {
        c = *C0(s);
    } else {
        c.r = (int)fn_8001EF44(1000, OSGetTime() / ((__OSBusClock / 4) / 1000), 0.0f, 255.0f);
        c.g = 0x80;
        c.b = 0x80;
    }
    Color save = o->col;
    o->col.r = c.r;
    o->col.g = c.g;
    o->col.b = c.b;
    fn_800140A0(o, a);
    fn_80013CF0(o, a, m);
    fn_800125A8(o, 0, a, m);
    o->col = save;
}
}
