/* fn_801F9030: builds the convoy screen widgets: hides the top bar entry and slides widget 0x100 off screen,
   creates the 12-category item list (0x13C, id 0x105) with its header row, fills it from the convoy and sorts
   it, then adds the title strip (0x40, id 0x10A) and the item detail box (0x48, id 0x109).
   Sibling of fn_80206310. The widget classes are in stock_list.h; compiler symbols are mapped in
   fn_801F9030.symbols.json; class and member names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/stock_list.h"
#pragma auto_inline off
#pragma inline_max_size(20000)
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E5448(void*, void*);
void fn_801E459C(void*, void*, void*, int);
void fn_801E495C(void*, void*, void*, int);
void* fn_801059B0(void);
void fn_801F28C0(void* p, void* arg);
void fn_801FDC38(void*, void*);
extern u8 lbl_803CA870[];
}
struct XY { s16 x, y; };
struct Bk { int n; u8* items; };
struct Item { int x0; u8 p4[0x24]; };
struct Top { u8 p[0x4e]; u8 x4e; u8 p4f[0x19]; u8 x68; };
struct Sc { u8 p[0x4c]; Top* x4c; u8 p50[4]; StockList* x54; StockInfo* x58; };
/* Empty list-sort comparator, passed by value. */
struct Cmp { };
enum Cat { CAT_FIRST, CAT_SECOND, CAT_END = 12 };
static inline Cat& operator++(Cat& c) { c = Cat(c + 1); return c; }
static inline void sortCat(StockList* s, Cat i, Cmp c) { fn_801FDC38((u8*)s + i * 0xc + 0x98, &c); }
static inline void sortAll(StockList* s) { for (Cat i = CAT_FIRST; i != CAT_END; ++i) sortCat(s, i, Cmp()); }
template <class T> static inline void keep(T*& slot, T* w) { slot = w; if (w) w->rc++; }
static inline void mv3(void* s, HbWidget* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E495C(s, w, &p, f); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { XY p; s16 y = w->y0; p.x = x; p.y = y; fn_801E459C(s, w, &p, 0); }
static inline void setCB(StockList* b, void (*f)(void*, void*), void* k) { b->a130 = (void*)f; b->a134 = k; }
static inline void fillAll(StockList* l, Bk* c) {
    for (int i = 0; i < c->n; i++) {
        Item* it = (Item*)(c->items + i * 0x28);
        if (it && it->x0) l->v4C(it, 0);
    }
}
/* In a block, not `extern "C" void fn_801F9030`: the closing brace keeps the merged unit's `#pragma pop` away from the
   function. Right behind it, the pop already applies to the function and inline_max_size is the default again (the
   list's constructor then stays a call). */
extern "C" {
void fn_801F9030(Sc* o) {
    { Top* t = o->x4c; t->x68 = 1; t->x4e = 0; }
    {
        HbWidget* w = (HbWidget*)fn_801E5640(o, 0x100, 0);
        if (w) mv3(o, w, w->x0, -0x24, 0);
    }
    keep(o->x54, new StockList());
    o->x54->id = 0x105;
    o->x54->a28 = 8;
    o->x54->a51 = 0;
    {
        Bk* c = (Bk*)fn_801059B0();
        fillAll(o->x54, c);
    }
    sortAll(o->x54);
    setCB(o->x54, fn_801F28C0, *(void**)lbl_803CA870);
    o->x54->v38();
    fn_801E5448(o, o->x54);
    mvR(o, o->x54, 0x135);
    {
        StockTitle* n = new StockTitle(0x31, 0x13, 0x200, 0x28, 0xbe);
        n->id = 0x10a;
        n->a28 = 8;
        fn_801E5448(o, n);
    }
    keep(o->x58, new StockInfo(0x197, 0x145, 0xf2, 0x58, 0x1f4));
    o->x58->id = 0x109;
    o->x58->a28 = 8;
    o->x58->owner = 0;
    o->x58->setItem(0);
    fn_801E5448(o, o->x58);
    mvR(o, o->x58, 0x143);
}
}
