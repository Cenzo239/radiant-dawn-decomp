/* fn_80202344: builds the item list widget of a shop scene (0xFC, eight category lists, with its tab header), fills
   it with the items of both unit lists and of the convoy and sorts every category. Same shape as fn_80206310.
   The classes are in sell_list.h. Their data is defined elsewhere: vtables lbl_8038E518 and lbl_8038E4E8 (tab header),
   lbl_8038E548 and lbl_8038CED8 (item list), lbl_8038CAF0 (WgList), lbl_8038CB1C (HbWidget); member pointers
   lbl_8038E4A4 and lbl_8038E4B0.
   Compiler symbols are mapped in fn_80202344.symbols.json; class and member names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/sell_list.h"
#include "game/rI_801DD7D4/sshop_str.h"
#pragma auto_inline off
#pragma inline_max_size(20000)
extern "C" {
void fn_801E5448(void*, void*);
void* fn_801E5640(void*, int, int);
int fn_80060754(void*);
void* fn_801059B0(void);
void fn_800D3BCC(void*, int);
extern void** lbl_804CB814;
extern u8 lbl_803CAB38[];
void fn_802044F4(void*, void*);
void fn_8014BED4(void*, void*);
void* fn_800D4188(const char*, void*);
}
/* Empty list-sort comparator, passed by value. */
struct EC { };
/* Iterating the category with an overloaded operator++ gives the `li i,0; mr z,i` pair. */
enum Cat { CAT_FIRST, CAT_SECOND, CAT_END = 8 };
static inline Cat& operator++(Cat& c) { c = Cat(c + 1); return c; }
static inline void sortCat(SellListBase* s, Cat i, EC c) { fn_802044F4((u8*)s + i * 0xc + 0x88, &c); }
static inline void sortAll(SellListBase* s) { for (Cat i = CAT_FIRST; i != CAT_END; ++i) sortCat(s, i, EC()); }

/* Unit list node: inventory of seven 0x28-byte items at +0x1BC. */
struct Item { int id; u8 p4[0x24]; };
struct Unit { u8 p[0xe8]; Unit* next; u8 p2[0x1bc - 0xec]; Item items[7]; };
struct Convoy { int count; Item* items; };
struct Ctx { void* x0; u8 p4[0x2c]; int x30; };
struct Sc { u8 p[0x40]; SellList* x40; u8 p44[4]; Ctx* x48; void* x4c; };
template <class T> static inline void setRef(T*& r, T* p) { r = p; if (p != NULL) p->rc++; }
static inline void addUnits(SellList* l, Unit* first) {
    for (Unit* u = first; u != NULL; u = u->next) {
        for (int i = 0; i < 7; i++) {
            Item* it = &u->items[i];
            if (it == NULL || it->id == 0) break;
            l->v4C(it, u);
        }
    }
}
/* In a block, not `extern "C" void fn_80202344`: the closing brace keeps the merged unit's `#pragma pop` away from the
   function. Right behind it, the pop already applies to the function and inline_max_size is the default again. */
extern "C" {
void fn_80202344(Sc* o) {
    {
        SellList* m = new SellList();
        setRef(o->x40, m);
    }
    o->x40->id = 0;
    o->x40->a28 = 8;
    addUnits(o->x40, (Unit*)lbl_804CB814[0]);
    addUnits(o->x40, (Unit*)lbl_804CB814[0xf]);
    if (fn_80060754(lbl_803CAB38)) {
        Convoy* c = (Convoy*)fn_801059B0();
        SellList* l = o->x40;
        for (int i = 0; i < c->count; i++) {
            Item* it = &c->items[i];
            if (it != NULL && it->id != 0) l->v4C(it, NULL);
        }
    }
    sortAll(o->x40);
    o->x40->a51 = 0;
    o->x40->v38();
    fn_801E5448(o, o->x40);
    fn_8014BED4(o->x48->x0, o);
    o->x4c = fn_800D4188("RID_BASE_SHOP_TALK_CHIP", o);
    fn_800D3BCC(o->x4c, 0xc);
    int s = o->x48->x30;
    void* w = fn_801E5640(o, -0x1000, 0);
    if (w != NULL) *(int*)((u8*)w + 0x64) = s;
}
}
