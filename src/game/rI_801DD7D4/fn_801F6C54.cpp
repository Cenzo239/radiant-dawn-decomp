/* fn_801F6C54: convoy screen commit. Pushes the two pending item buffers (lbl_803CA870[0], [1]) to the two unit
 * widgets and into the convoy list widget (keeping its cursors), re-sorts the twelve category lists, then
 * removes the first buffer's seven entries from the lists again and closes the scene. Same instructions as
 * fn_801F3D28.
 * Register levers: enum sort counter with an overloaded ++; first buffer is a named local, second is read
 * inside the inline (fillAt); the empty-entry test sits inside erase(), after the item address.
 * The scene, list and item types are the ones of fn_shop.h; they are repeated here because that header's
 * prototypes clash with fn_wf.h (fn_801E7A28) in the merged link unit. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_803CA870[];
struct Sc { u8 pad[0x4c]; void* x4c; void* x50; void* x54; };
typedef struct LS { struct LS* prev; struct LS* next; void* val; } LS;
typedef struct Item { int* x0; u8 pad[0x22]; u8 x26; } Item;
struct E0 { };
struct B2 { E0 op; Item* v; B2(Item* x) : v(x) {} };
class VL { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); };
void fn_80079210(void*);
void fn_80083B78(void*);
void* fn_80081194(void*, void*);
void* memcpy(void*, const void*, u32);
void fn_801FEA10(void*, void*);
void fn_801FDC38(void*, void*);
void fn_801FE76C(void*, int);
void fn_801E5890(void*);
extern u8 lbl_8038D690[];
class VT { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); };
class VQ { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(void*, void*); };
struct Sl { int size; LS* prev; LS* next; };
struct PS { u8 p[0x70]; s16 cur[12]; u8 p88[0x10]; Sl l[12]; };
struct Ent { u8 p[0x1bc]; int e[7][10]; };
/* Empty list-sort comparator, passed by value. */
struct Cmp { };
enum Cat { CAT_FIRST, CAT_SECOND, CAT_END = 12 };
static inline Cat& operator++(Cat& c) { c = Cat(c + 1); return c; }
static inline void sortCat(PS* s, Cat i, Cmp c) { fn_801FDC38(&s->l[i], &c); }
#define G0 (((void**)lbl_803CA870)[0])
#pragma use_lmw_stmw on
static inline void clamp(int j, Sl* l, s16* cur) {
    s16* c = cur;
    for (j = 0; j < 12; l++, c++, j++) {
        if (*c >= (u32)l->size) *c = l->size - 1;
    }
}
static inline void fill0(PS* s, u8* a, u8* b, int& i) {
    int* p;
    memcpy(b, s->cur, 0x18);
    fn_801FEA10(s, a);
    p = (int*)(a + 0x1bc);
    for (i = 0; i < 7; i++, p += 10) {
        if (p == NULL || *p == 0) break;
        ((VQ*)s)->v4C(p, a);
    }
    memcpy(s->cur, b, 0x18);
}
static inline void fill(PS* s, u8* a, u8* b) { int i; fill0(s, a, b, i); }
static inline void fillAt(PS* s, u8** a, u8* b) { int i; fill0(s, *a, b, i); }
static inline LS* lbegin(Sl* l) { return l->next; }
static inline LS* lend(Sl* l) { return (LS*)&l->prev; }
static inline LS* find(Sl* l, B2 p) {
    LS* f = lbegin(l);
    LS* e = lend(l);
    while (f != e && f->val != p.v) f = f->next;
    return f;
}
static inline void erase(PS* s, Sl* ll, Sl*& l2, u8* q) {
    Item* it = (Item*)(q + 0x1bc);
    if (*(int*)(q + 0x1bc) == 0) return;
    l2 = ll;
    for (int j = 0; j < 12; l2++, j++) {
        LS* f = find(l2, B2(it));
        if (f != (LS*)&l2->prev) {
            f->prev->next = f->next;
            f->next->prev = f->prev;
            fn_80079210(f);
            u32 sz = --l2->size;
            s16& c = s->cur[j];
            if (c >= sz) c = sz - 1;
            break;
        }
    }
}
struct Gs { u8* a; u8* b; };
static inline void sortAll(PS* s) { for (Cat i = CAT_FIRST; i != CAT_END; ++i) sortCat(s, i, Cmp()); }
static inline void sync0(void* a, void* b) {
    ((VT*)a)->v34(((Gs*)lbl_803CA870)->a);
    ((VT*)b)->v34(((Gs*)lbl_803CA870)->b);
}
static inline void sync(Sc* o) { sync0(o->x4c, o->x50); }
void fn_801F6C54(Sc* o) {
    Sl* l2;
    s16* cc;
    Sl* ll;
    PS* s;
    int k;
    u8* a0;
    u8 b0[0x18];
    u8 b1[0x18];
    sync(o);
    s = (PS*)o->x54;
    a0 = ((Gs*)lbl_803CA870)->a;
    fill(s, a0, b0);
    ll = s->l;
    cc = s->cur;
    clamp(0, ll, cc);
    fillAt(s, &((u8**)lbl_803CA870)[1], b1);
    clamp(0, ll, cc);
    sortAll(s);
    for (k = 0; k < 7; k++) {
        u8* q = (u8*)G0 + k * 0x28;
        erase(s, ll, l2, q);
    }
    {
        int q = ((VL*)s)->v34();
        fn_801FE76C(s, s->cur[q]);
    }
    fn_801E5890(o);
    fn_80081194(lbl_8038D690, o);
    fn_80083B78(o);
}
#pragma use_lmw_stmw off
}
