/* fn_8020B8C8: builds the two widgets of a shop scene: the item list by category (0xE0, with its tab header) and the
   item description panel (0x44). Sibling of fn_80206310, which has three category lists.
   The classes of the item list are in shop_lists.h.
   Compiler symbols are mapped in fn_8020B8C8.symbols.json; class and member names are guesses. */
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/shop_lists.h"
#include "game/rI_801DD7D4/shop_str.h"
#pragma auto_inline off
#pragma inline_max_size(20000)
extern "C" {
extern u8 lbl_8038E198[];
void fn_80210F10(void*, void*);
void fn_8014BED4(int, void*);
void* fn_800D4188(const char*, void*);
void fn_800D3BCC(void*, int);
}
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The member functions the item list hands out (shop_lists.h): the one that empties a category list and, for the tab
   header, the list's own that goes to another category. */
extern "C" {
WgCall<WeaponShopCatList>::Fn lbl_8038F440 = &WeaponShopCatList::clear;
WeaponShopTabFn lbl_8038F44C = &WeaponShopListBase::v60;
}
#endif
/* Empty list-sort comparator, passed by value. */
struct EC { };
/* Iterating the category with an overloaded operator++ gives the `li i,0; mr z,i` pair. */
enum Cat { CAT_FIRST, CAT_SECOND, CAT_END = 6 };
static inline Cat& operator++(Cat& c) { c = Cat(c + 1); return c; }
static inline void sortCat(WeaponShopListBase* s, Cat i, EC c) { fn_80210F10((u8*)s + i * 0xc + 0x80, &c); }
static inline void sortAll(WeaponShopListBase* s) { for (Cat i = CAT_FIRST; i != CAT_END; ++i) sortCat(s, i, EC()); }

/* Item description panel: vtable lbl_8038E198. Written over the plain widget struct: with a C++ constructor
   the new pointer takes r26 instead of r27. */
struct Panel { WF w; int a40; };
/* Node of the scene's stock list and of a category list (std::list of item pointers). */
struct LS { LS* prev; LS* next; void* val; };
struct Sc {
    u8 p0[0x44];
    LS* last; LS* first;    /* 0x44: end node of the stock list */
    WeaponShopList* list; void* p50; Panel* panel;
    u8 p58[8]; f32 x60;
    int* x64; void* x68;
};
template <class T> static inline void setRef(T*& r, T* p) { r = p; if (p != NULL) p->rc++; }
static inline Panel* newPanel() {
    Panel* o = (Panel*)fn_80079150(sizeof(Panel));
    if (o != NULL) {
        wfInit(&o->w, 0x1a2, 0x149, 0x28a, 0x173, 0xe8, 0x2a, 500, 0x10);
        o->w.vt = lbl_8038E198;
        o->a40 = 0;
        ((Lst*)o)->v2C();
    }
    return o;
}
static inline void addPanel(Sc* o) {
    Panel* u = newPanel();
    o->panel = u;
    if (u != NULL) u->w.rc++;
}
static inline LS* adv(LS* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) it = it->next;
    } else {
        for (; n < 0; n++) it = it->prev;
    }
    return it;
}
/* The selected entry of category i, NULL if the category is empty. */
static inline void** entry(WeaponShopList* w, int i) {
    u8* c = (u8*)w + i * 2;
    u8* s = (u8*)w + i * 12;
    if (*(int*)(s + 0x80) == 0) return NULL;
    s16 n = *(s16*)(c + 0x64);
    LS* it = adv(*(LS**)(s + 0x80 + 8), n);
    return &it->val;
}
static inline void** curVal(WeaponShopList* w) { return entry(w, w->v34()); }
/* In a block, not `extern "C" void fn_8020B8C8`: the closing brace keeps the merged unit's `#pragma pop` away from the
   function. Right behind it, the pop already applies to the function and inline_max_size is the default again. */
extern "C" {
void fn_8020B8C8(Sc* o) {
    {
        WeaponShopList* m = new WeaponShopList();
        setRef(o->list, m);
    }
    o->list->id = 0;
    o->list->a28 = 8;
    o->list->v64(o->x60);
    LS* n = o->first;
    LS* e = (LS*)&o->last;
    while (n != e) {
        o->list->v4C(&n->val, 0);
        n = n->next;
    }
    sortAll(o->list);
    o->list->a51 = 0;
    fn_801E5448(o, o->list);
    addPanel(o);
    o->panel->w.id = 1;
    o->panel->w.a28 = 8;
    if (curVal(o->list) != NULL) {
        int v = *(int*)curVal(o->list);
        o->panel->a40 = v;
    }
    fn_8014BED4(*o->x64, o);
    o->x68 = fn_800D4188("RID_BASE_SHOP_TALK_CHIP", o);
    fn_800D3BCC(o->x68, 0xc);
}
}
