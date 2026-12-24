/* fn_801F3D28: takes the two pending units (lbl_803CA870[0..1]) into the twelve-list item box: adds each
 * unit's seven items keeping the list cursors (then clamps them), sorts the twelve lists, removes the
 * first unit's items from the lists again, and refreshes the selection.
 * Shapes that matter:
 * - the list kind is an enum stepped by an overloaded operator++; an int counter turns the
 *   `mr z,i` before the sort loop into `li z,0`;
 * - eraseItem owns `it` and `j`, in that declaration order;
 * - addUnitA/addUnitB differ only in the declaration order of i and p and in inline depth, which picks
 *   their saved registers (stand-in: the original is probably one method).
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
struct Cmp;
void fn_801FE76C(void*, int);
void fn_801E5890(void*);
extern u8 lbl_8038D690[];
class VT { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); };
class VQ { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(void*, void*); };
struct Sl { int size; LS* prev; LS* next; };
struct PS { u8 p[0x70]; s16 cur[12]; u8 p88[0x10]; Sl l[12]; };
struct Ent { u8 p[0x1bc]; Item e[7]; };
struct Cmp { };
void fn_801FDC38(void*, Cmp);
enum Kind { KIND_0, KIND_MAX = 12 };
#define G0 (((void**)lbl_803CA870)[0])
}
inline Kind& operator++(Kind& k) { return k = Kind(k + 1); }
extern "C" {
#pragma use_lmw_stmw on
static inline void clamp(int j, Sl* ll, s16* cc) {
    s16* c;
    Sl* l;
    l = ll;
    c = cc;
    for (j = 0; j < 12; l++, c++, j++) {
        if (*c >= (u32)l->size) *c = l->size - 1;
    }
}
static inline void addUnitB(PS* s, u8* a, u8* b) {
    int* p;
    int i;
    memcpy(b, s->cur, 0x18);
    fn_801FEA10(s, a);
    p = (int*)(a + 0x1bc);
    for (i = 0; i < 7; i++, p += 10) {
        if (p == NULL || *p == 0) break;
        ((VQ*)s)->v4C(p, a);
    }
    memcpy(s->cur, b, 0x18);
}
static inline void addUnitA_(PS* s, u8* a, u8* b) {
    int i;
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
static inline void addUnitA(PS* s, u8* a, u8* b) { addUnitA_(s, a, b); }
static inline LS* lend(Sl* l) { return (LS*)&l->prev; }
static inline LS* findVal(LS* f, LS* l, B2 p) { while (f != l && f->val != p.v) f = f->next; return f; }
static inline LS* findItem(Sl* l, Item* it) { return findVal(l->next, lend(l), B2(it)); }
static inline void eraseItem(PS* s, Sl* ll, Sl*& l2, int k) {
                Item* it;
                int j;
                it = &((Ent*)G0)->e[k];
                if (it->x0 == NULL) return;
                l2 = ll;
                for (j = 0; j < 12; l2++, j++) {
                    LS* f = findItem(l2, it);
                    if (f != lend(l2)) {
                        f->prev->next = f->next;
                        f->next->prev = f->prev;
                        fn_80079210(f);
                        {
                            u32 sz = --l2->size;
                            s16& c = s->cur[j];
                            if (c >= sz) c = sz - 1;
                        }
                        break;
                    }
                }
}
static inline void sortAll(PS* s) {
    for (Kind i = KIND_0; i != KIND_MAX; ++i) fn_801FDC38(&s->l[i], Cmp());
}
struct Gs { u8* a; u8* b; };
void fn_801F3D28(Sc* o) {
    Sl* l2;
    s16* cc;
    Sl* ll;
    PS* s;
    int k;
    u8* a1;
    u8* a0;
    void* w;
    u8 b0[0x18];
    u8 b1[0x18];
    {
        w = o->x50;
        ((VT*)o->x4c)->v34(((Gs*)lbl_803CA870)->a);
        ((VT*)w)->v34(((Gs*)lbl_803CA870)->b);
    }
    s = (PS*)o->x54;
    a0 = ((Gs*)lbl_803CA870)->a;
    addUnitA(s, a0, b0);
    ll = s->l;
    cc = s->cur;
    clamp(0, ll, cc);
    a1 = ((u8**)lbl_803CA870)[1];
    addUnitB(s, a1, b1);
    clamp(0, ll, cc);
    sortAll(s);
    {
        for (k = 0; k < 7; k++) {
            eraseItem(s, ll, l2, k);
        }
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
