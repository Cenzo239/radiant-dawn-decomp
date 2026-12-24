/* fn_8021C31C (0x31C): set-up of the 5-card selector (fn_8021C6FC is its per-frame update). Sizes the widget,
 * picks the winning card by weight from the card table, then builds the five card widgets, giving the selected slot
 * the winner and every other slot a random card that isn't used yet. Field names are guesses.
 * Exact, from equiv/fn_8021C31C.cpp (36 real words). Levers:
 *  - the size-setter at the top is spelled as in fn_8021D17C (wW/wH accessors, setC with both halves as arguments);
 *  - the card widget is a real C++ class built with `new` (card_widget.h). `z - 1` is computed inside its
 *    constructor, which puts x + w in r4 and the z value in r0;
 *  - the card slot pointer is an explicit local, as in fn_8021C6FC, declared after `n`. Left to strength reduction
 *    (`o->a4c[k]`) it is coloured before `n` and the two swap r21/r22;
 *  - the loop steps k, the slot pointer, then x.
 * Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__5CardW = lbl_8038F868; __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#include "game/rI_801DD7D4/card_widget.h"
#include "game/rI_801DD7D4/forge_tu.h"
#pragma auto_inline off

/* The selector: five cards, the index of the winner, and a saved random state. */
class SO : public HbWidget {
public:
    u8 p40[0xc]; CardW* a4c[5]; u8 p60; s8 a61; u8 a62[1];
    virtual int v0C(void*, int);
};

struct Card { u8 p[8]; u8 a8; u8 p9[3]; };
struct CD { int n; Card c[1]; };

extern "C" {
int* fn_80077064(const char*);
void fn_80089BFC(void*);
void fn_80089BDC(void*);
u32 fn_80089C1C(void);
u32 fn_80089ED0(void);
void fn_801E2F40(void*, void*);
extern u8 lbl_803CAB38[];
}

static inline s16 wW(HbWidget* w) { return w->x1 - w->x0; }
static inline s16 wH(HbWidget* w) { return w->y1 - w->y0; }
static inline void setI2(HbWidget* w, int a, int b, int c, int d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
static inline void setC(HbWidget* w, s16 a, s16 b) { w->a1a = a; w->a1c = b; }
static inline CD* cd() { return (CD*)fn_80077064("FSHOP_CARD_DATA"); }

extern "C" void fn_8021C31C(SO* o) {
    u8 st[4];
    s8 n;
    u8 r;
    u8 sum;
    SO* it;
    int x;
    int sel;
    int k;
    s8 i;

    setI2(o, 0, 0, wW(o), wH(o));
    o->tx = 0;
    o->ty = 0;
    setC(o, wW(o) >> 1, wH(o) >> 1);

    n = cd()->n;
    fn_80089BFC(st);
    fn_80089BDC(lbl_803CAB38 + 0x94);
    r = fn_80089C1C();
    sum = 0;
    o->a61 = sum;
    for (i = 0; i < n; i++) {
        Card* q = cd()->c;
        q += i;
        sum = sum + q->a8;
        if (r < sum) {
            o->a61 = i;
            break;
        }
    }
    fn_80089BFC(o->a62);
    fn_80089BDC(st);

    sel = fn_80089ED0() % 5;
    for (it = o, k = 0, x = 0; k < 5; k++, it = (SO*)((u8*)it + 4), x += 0x78) {
        if (it->a4c[0] != NULL) o->v0C(it->a4c[0], 0);
        it->a4c[0] = new CardW(x, o->a26);
        it->a4c[0]->a28 = 8;
        it->a4c[0]->sy = 0.0f;
        if (k == sel) {
            it->a4c[0]->a40 = o->a61;
        } else {
            s8 v;
            do {
                v = fn_80089ED0() % (u32)n;
                if (v == o->a61) {
                    v = -1;
                } else {
                    for (int j = 0; j < k; j++) {
                        if (v == o->a4c[j]->a40) { v = -1; break; }
                    }
                }
            } while (v == -1);
            it->a4c[0]->a40 = v;
        }
        fn_801E2F40(o, it->a4c[0]);
    }
}
