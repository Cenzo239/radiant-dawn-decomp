/* fn_80214C00: second step of the support screen. Builds the panel of the chosen unit (0x6c widget, id 0x84, starts
   off the left edge) and the list of possible partners (0x88 unit list, id 0x82), and fills the list from both unit
   chains with every unit except the chosen one.
   Exact; first matched with decompdecomp agents, here on top of fn_wf.h.
   Levers: the filter is a functor returned by value and copied once inside the inline that walks the chain (two
   8-byte stack copies per call); the list's second sentinel goes through its own inline and the first one doesn't
   (the other way round, as in fn_wf.h's l84Init, swaps r25/r26).
   The code is C++ (functor, virtual calls) although the file is named .c. */
#pragma cplusplus on
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
struct S48 { u8 p[0x44]; void* a44; L84* a48; };
static inline void gInitB(G40* g, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    wfInit(&g->w, x0, y0, x1, y1, ix1, iy1, a26, fl);
    g->w.vt = lbl_8038CAF0;
    g->a40 = 0;
    {LN* l = &g->l44; l->next = l; l->prev = l;}
}
static inline void lnInitB(L84* o) { LN* l = &o->l74; l->next = l; l->prev = l; }
static inline void l84InitB(L84* o, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    gInitB((G40*)o, x0, y0, x1, y1, ix1, iy1, a26, fl);
    o->w.vt = lbl_8038CD00;
    o->a4c = 0;
    o->a50 = 1;
    o->a51 = 0;
    o->a52 = 0;
    o->a56 = -0x8000;
    o->a58 = -0x8000;
    o->a5a = 0;
    o->a5c = 3;
    o->a5e = 0x1e;
    o->a60 = 0.0f;
    o->a64 = 0;
    o->a70 = 0; lnInitB(o); o->a7c = 0;
    ((Lst*)o)->v2C();
}
static inline L6C* newPanel(void) {
    L6C* o = (L6C*)fn_80079150(0x6c);
    if (o != NULL) {
        l6cInit(o, -0x34, 0x45, 0xd4, 0x17f, 0x108, 0x13a, 0x1d6, 0x10);
        o->w.vt = lbl_8038F548;
        ((Lst*)o)->v2C();
    }
    return o;
}
static inline L84* newList(void) {
    L84* o = (L84*)fn_80079150(0x88);
    if (o != NULL) {
        l84InitB(o, 0x18c, 0x45, 0x294, 0x17f, 0x108, 0x13a, 0x1d6, 0x10);
        o->w.vt = lbl_8038CC9C;
        o->a84 = 0;
        ((Lst*)o)->v2C();
    }
    return o;
}
/* "every unit except x"; the empty first member keeps the functor in memory */
struct Pred {};
struct Except {
    Pred op;
    void* x;
    bool operator()(void* u) const { return u != x; }
};
static inline Except except(void* x) { Except f; f.x = x; return f; }
static inline void addIf(Lst* l, u8* u, const Except& f) {
    if (u != NULL) {
        Except t(f);
        while (u != NULL) {
            if (t(u)) l->v30(u);
            u = *(u8**)(u + 0xe8);
        }
    }
}
/* (linkage on the definition itself: the generator drops an `extern "C" { }` wrapper around a .c file's code when
   the unit is built with `cnative`) */
extern "C" void fn_80214C00(S48* s) {
    void* x = fn_801E7A28(s->a44);
    L6C* o = newPanel();
    o->w.id = 0x84;
    o->w.a28 = 8;
    o->a40 = x;
    fn_801E5448(s, o);
    L84* r = newList();
    s->a48 = r;
    if (r != NULL) ++r->w.rc;
    s->a48->w.id = 0x82;
    s->a48->w.a28 = 8;
    addIf((Lst*)s->a48, (u8*)lbl_804CB814[0], except(x));
    addIf((Lst*)s->a48, (u8*)lbl_804CB814[0xf], except(x));
    s->a48->a84 = x;
    fn_801E5448(s, s->a48);
}
