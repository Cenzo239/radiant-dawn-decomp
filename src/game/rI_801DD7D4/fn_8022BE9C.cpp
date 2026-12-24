/* fn_8022BE9C: cursor draw of the name entry line (slot +0x20 of its vtable lbl_80390468, next to the text draw
   fn_8022BCA0). Eases the cursor position (a76/a78, -0x8000 = not placed yet) toward character a74, 14 pixels
   each, and draws a two-line underline. Its alpha pulses every 500 ms while the parent is the active entry of
   the draw context (guessed), else it is solid.
   Levers:
   - The conversion slot. MWCC frees int/float conversion temporaries only at real control flow. An
     `if (c) f = a; else f = b;` is folded like `f = c ? a : b` and frees nothing, so the fctiwz of the alpha got a
     second slot (frame 0x40). With two statements in the then arm (`s`, then `f`) the slot is reused (0x30).
   - Each local is declared right after the one it shares a register with (v78/parent, cur/active, t/x). The
     corners x2, x3, y2 are s16 locals set before the colour, as in fn_8022ADF0. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E720(f32);
int fn_8028DB44(int);       /* abs */
int fn_8017F990(int, int);  /* timer in ms, wrapped to the range */
double fn_80295940(double); /* sin */
void fn_801D6F1C(s16, s16, s16, s16, u32, const C4&); /* line from (x, y) to (x2, y2) */
}
struct Ctx { u8 p[0x34]; int a34; struct { u8 p[8]; void* a8; }* a38; };
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(void*); virtual int v18(void*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; u8 p40[0x34]; s16 a74, a76, a78;
};
extern "C" void fn_8022BE9C(MV* o, Ctx* c) {
    s16 v78;
    void* parent;
    s16 cur;
    void* active;
    s16 t;
    s16 x;
    s16 y;
    f32 f;
    o->v18(c);
    fn_8007E154();
    fn_8007E720(-0.2f);
    fn_8007E164();
    t = o->a74 * 14;
    cur = o->a76;
    if (cur == -0x8000 || (v78 = o->a78) == -0x8000 || (fn_8028DB44(cur - t) <= 1 && fn_8028DB44(v78) <= 1)) {
        o->a76 = t;
        o->a78 = 0;
    } else {
        o->a76 = (cur + t) >> 1;
        o->a78 = o->a78 >> 1;
    }
    x = o->a76;
    y = o->a78;
    fn_8007E154();
    fn_8007E720(0.1f);
    fn_8007E164();
    parent = o->parent;
    if (c->a34 != 0) active = c->a38->a8;
    else active = NULL;
    f = fn_8017F990(0, 500) / 500.0f;
    if (active == parent) {
        f32 s = fn_80295940(6.2831855f * f);
        f = 0.5f * s + 0.5f;
    } else {
        f = 1.0f;
    }
    {
        s16 x2 = x + o->tx;
        s16 x3 = x2 + 14;
        s16 y2 = (s16)(y + o->ty) + 25;
        C4 k;
        k.r = 0x9c;
        k.g = 0x80;
        k.b = 0x12;
        k.a = 255.9f * f;
        fn_801D6F1C(x2, y2 - 1, x3, y2 - 1, o->flags, k);
        fn_801D6F1C(x2, y2, x3, y2, o->flags, k);
    }
}
