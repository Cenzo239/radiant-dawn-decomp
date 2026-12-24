/* fn_802267D8 (0x418): opens the item page for the unit in lbl_803CA870. Slides the unit list (id 0x81) out, builds
 * the item list (id 0x85, 0x88 bytes, vtable lbl_8038FEB4, kept at 0x54) and adds every item the unit can use, then
 * builds the item detail box (id 0x88, 0x44 bytes, vtable lbl_8038FB60, kept at 0x58) for the list's current item.
 *
 * The item test is a pointer to member function and its argument (constant lbl_803900D8), copied once per call, so
 * this is C++ in a .c file: the pragma has to stay ahead of the include. For the merged unit, keep the function at
 * the top level (not in a namespace, where tools/build/gen_tu.py does not find it), each prototype with its own
 * `extern "C"`, and no empty parameter lists. Names and fields are guesses. */
#pragma cplusplus on
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off

struct Item { u8 p[0x1f]; u8 a1f; };
struct ItemTest { int (Item::*fn)(void*); void* unit; };
/* Item list: the head of the unit list (G40) with its second node at 0x78. */
struct ItemList {
    G40 g; int a4c; void* unit; u8 a54, a55; s16 a56, a58, a5a, a5c, a5e, a60, a62; f32 a64; s16 a68; u8 p6a[0xa];
    int a74; LN l78; u8 (*a80)(void*, void*); void* a84;
};
struct ItemBox { WF w; void* a40; };
struct ItemPage { u8 p[0x54]; ItemList* a54; ItemBox* a58; };

extern "C" void* fn_801E5640(void*, int, int);         /* child widget by id */
extern "C" void fn_801E495C(void*, void*, void*, int); /* slides a child out */
extern "C" u8 fn_80226BF0(void*, void*);
extern "C" Item* fn_8010B22C(int);                     /* item by index */
extern "C" void fn_802236D8(void*);
extern "C" void* fn_80223998(void*);                   /* the list's current item */
extern "C" void* fn_8011A158(void*);
extern "C" u8 lbl_8038FEB4[], lbl_8038FB60[];
extern "C" u8 lbl_803CA870[0x130];                     /* 0x0: unit */
extern "C" ItemTest lbl_803900D8;                      /* points at fn_80119F24 */
extern "C" int lbl_804CB7A8;                           /* number of items */

static inline void gInitB(G40* g, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    wfInit(&g->w, x0, y0, x1, y1, ix1, iy1, a26, fl);
    g->w.vt = lbl_8038CAF0;
    g->a40 = 0;
    {LN* l = &g->l44; l->next = l; l->prev = l;}
}

extern "C" void fn_802267D8(ItemPage* s) {
    Item* it;
    ItemBox* b;
    ItemList* l;
    WF* a = (WF*)fn_801E5640(s, 0x81, 0);
    if (a != NULL && a->y0 != -0x24) {
        s16 q[2];
        q[0] = a->x0;
        q[1] = -0x24;
        fn_801E495C(s, a, q, 0);
    }
    ItemList* o = (ItemList*)fn_80079150(0x88);
    if (o != NULL) {
        gInitB(&o->g, 0x191, 0x48, 0x299, 0x108, 0x108, 0xc0, 0x1e0, 0x10);
        o->g.w.vt = lbl_8038FEB4;
        o->a4c = 0;
        o->unit = 0;
        o->a54 = 1;
        o->a55 = 0;
        o->a56 = 0;
        o->a5a = -0x8000;
        o->a5c = -0x8000;
        o->a5e = 0;
        o->a60 = 1;
        o->a62 = 0x21;
        o->a64 = 0.0f;
        o->a68 = 0;
        o->a74 = 0;
        LN* n = &o->l78;
        n->next = n;
        n->prev = n;
        o->a80 = 0;
        ((Lst*)o)->v2C();
    }
    s->a54 = o;
    if (o != NULL) o->g.w.rc++;
    s->a54->g.w.id = 0x85;
    s->a54->g.w.a28 = 8;
    {
        ItemList* c;
        void* u = *(void**)lbl_803CA870;
        c = s->a54;
        c->a80 = fn_80226BF0;
        c->a84 = u;
    }
    s->a54->a54 = 0;
    s->a54->unit = *(void**)lbl_803CA870;
    ItemTest t;
    ItemTest t0 = { lbl_803900D8.fn, *(void**)lbl_803CA870 };
    l = s->a54;
    t = t0;
    for (int i = 0; i < lbl_804CB7A8; ++i) {
        it = fn_8010B22C(i);
        if (it->a1f) {
            ItemTest f = t;
            if ((it->*f.fn)(f.unit)) ((Lst*)l)->v30(it);
        }
    }
    fn_802236D8(s->a54);
    fn_801E5448(s, s->a54);
    b = (ItemBox*)fn_80079150(0x44);
    if (b != NULL) {
        wfInit(&b->w, 0x198, 0x13c, 0x28e, 0x19c, 0xf6, 0x60, 0x1e0, 0x10);
        b->w.vt = lbl_8038FB60;
        b->a40 = 0;
        ((Lst*)b)->v2C();
    }
    s->a58 = b;
    if (b != NULL) b->w.rc++;
    s->a58->w.id = 0x88;
    s->a58->w.a28 = 8;
    void* v = fn_80223998(s->a54) ? fn_8011A158(fn_80223998(s->a54)) : 0;
    s->a58->a40 = v;
    fn_801E5448(s, s->a58);
}
