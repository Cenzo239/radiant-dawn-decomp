/* fn_802038BC: shop "sell" confirm callback. Case 0x81 takes the selected item out of the list window, pays for
 * it, and either rebuilds the unit's lists or unlinks the item from its category list, then re-sorts the eight
 * lists. Case 0x80 shows the cancel message.
 * Levers: enum counter with overloaded operator++ in sortAll (`li i,0; mr z,i`); per-list clampOne inline;
 * `l` declared last and a named end pointer `e` in the removal loop (saved-register order of j and l).
 * The shared declarations are the ones of fn_shop.h this file uses, copied: that header has no linkage block of its
 * own and declares fn_801E7A28 with another return type than fn_wf.h, which the link unit also includes. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
extern char lbl_803CAB38[];
extern u8 lbl_803CA870[];
typedef struct W { u8 pad[0x64]; const char* x64; } W;
W* fn_801E5640(void*, int, int);
#if TARGET_PC
FE10_PROTO void fn_8014C2AC(p32arg);
#else
void fn_8014C2AC(int);
#endif
void fn_80083DC4(void*, int);
int fn_800626E0(void*);
void fn_800615DC(void*, int);
void fn_80079210(void*);
class VL { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); };
typedef struct LS { struct LS* prev; struct LS* next; void* val; } LS;
typedef struct Item { int* x0; u8 pad[0x22]; u8 x26; } Item;
struct E0 { };
struct B2 { E0 op; Item* v; B2(Item* x) : v(x) {} };
static inline LS* findIf(LS* f, LS* l, B2 p) { while (f != l && f->val != p.v) f = f->next; return f; }
static inline LS* adv(LS* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) it = it->next;
    } else {
        for (; n < 0; n++) it = it->prev;
    }
    return it;
}
/* value slot of the entry under the cursor of list i, or NULL when the list is empty (lists at +0x88, cursors at +0x68) */
static inline void** atC(VL* w, int i) {
    u8* c; u8* s;
    c = (u8*)w + i * 2;
    s = (u8*)w + i * 12;
    if (*(int*)(s + 0x88) == 0) return NULL;
    {
        s16 n = *(s16*)(c + 0x68);
        LS* it = adv(*(LS**)(s + 0x88 + 8), n);
        return &it->val;
    }
}
void* memcpy(void*, const void*, u32);
void* fn_80081194(void*, void*);
void fn_80204A08(void*, void*);
void fn_802044F4(void*, void*);
void fn_80205594(void*, int);
int fn_80111094(void*);
void* fn_801116B8(void*);
void fn_80110D38(void*);
void fn_8012A850(void*);
void fn_80102C6C(void*, void*, int, int, int);
extern u8 lbl_8038E4C0[];
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_804CA9B8[8];
#else
/* the animation the seller goes back to: "wait" in Shift-JIS */
char lbl_804CA9B8[] = "\x91\xD2\x8B\x40";
#endif
class VQ { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(void*, void*); };
struct Sl { int size; LS* prev; LS* next; };
struct PF { u8 p[0x68]; s16 cur[8]; u8 p78[0x10]; Sl l[8]; };
struct EC { };
/* List index. Iterating it with an overloaded operator++ produces the `li i,0; mr z,i` pair. */
enum Cat { CAT_FIRST, CAT_SECOND, CAT_END = 8 };
}
static inline Cat& operator++(Cat& c) { c = Cat(c + 1); return c; }
extern "C" {
static inline void sortCat(PF* w, Cat i, EC c) { fn_802044F4((u8*)w + i * 0xc + 0x88, &c); }
static inline void sortAll(PF* w) { for (Cat i = CAT_FIRST; i != CAT_END; ++i) sortCat(w, i, EC()); }
struct Msgs2 { int x0; int x4; int x8; int xc; u8 p[0x18]; const char* x28; };
#define HELPS(o, fld) {     const char* s = o->x48->fld;     W* p = fn_801E5640(o, -0x1000, 0);     if (p != NULL) {         p->x64 = s;     } }
struct Sf { u8 p[0x40]; PF* x40; u8 p44[4]; Msgs2* x48; };
struct It2 { u8 p[5]; u8 f7 : 1; u8 rest : 7; };
#pragma use_lmw_stmw on
static inline void clampOne(PF* w, int j) {
    Sl* l = &w->l[j];
    s16* c = &w->cur[j];
    if (*c >= (u32)l->size) *c = l->size - 1;
}
static inline void clamp(PF* w) { for (int j = 0; j < 8; j++) clampOne(w, j); }
void fn_802038BC(Sf* o) {
    PF* w;
    u8* u;
    It2* it;
    int a;
    int i;
    int* p;
    int j;
    Sl* l;
    u8 buf[0x10];
    switch (lbl_803CA870[0xc]) {
    case 0x81: {
        void** s;
        w = o->x40;
        s = atC((VL*)w, ((VL*)w)->v34());
        it = (It2*)s[0];
        u = (u8*)s[1];
        a = fn_80111094(it);
        { int m = fn_800626E0(lbl_803CAB38); fn_800615DC(lbl_803CAB38, m + a); }
        if (it->f7 && (*(int*)fn_801116B8(it) & 0x100) && (*(u32*)(u + 0x10c) & 0x800000)) {
            it->f7 = 0;
            ((u8**)lbl_803CA870)[1] = u;
            fn_80081194(lbl_8038E4C0, o);
        }
        fn_80110D38(it);
        if (u != NULL) {
            fn_8012A850(u);
            memcpy(buf, w->cur, 0x10);
            fn_80204A08(w, u);
            p = (int*)(u + 0x1bc);
            for (i = 0; i < 7; i++, p += 10) {
                if (p == NULL || *p == 0) break;
                ((VQ*)w)->v4C(p, u);
            }
            memcpy(w->cur, buf, 0x10);
            clamp(w);
            fn_80102C6C(u, lbl_804CA9B8, 2, 0, 0);
        } else {
            l = w->l;
            for (j = 0; j < 8; l++, j++) {
                LS* e = (LS*)&l->prev;
                LS* f = findIf(l->next, e, B2((Item*)it));
                if (f != (LS*)&l->prev) {
                    f->prev->next = f->next;
                    f->next->prev = f->prev;
                    fn_80079210(f);
                    {
                        u32 sz = --l->size;
                        s16& c = w->cur[j];
                        if (c >= sz) c = sz - 1;
                    }
                    break;
                }
            }
        }
        sortAll(w);
        {
            int q = ((VL*)w)->v34();
            fn_80205594(w, w->cur[q]);
        }
        fn_8014C2AC(o->x48->x8);
        HELPS(o, x28);
        fn_80083DC4(o, 5);
        break;
    }
    case 0x80:
        fn_8014C2AC(o->x48->xc);
        HELPS(o, x28);
        fn_80083DC4(o, 5);
        break;
    }
}
#pragma use_lmw_stmw off
}
