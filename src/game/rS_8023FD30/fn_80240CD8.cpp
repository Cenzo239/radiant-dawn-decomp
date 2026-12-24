/* fn_80240CD8 (0x3E8): draw of the talk list window (slot +0x1C of its vtable lbl_80390EF4). Clips to the window's
 * inner rectangle, eases the scroll offset back to 0 by 7.5 per frame, walks the item list to the first visible row,
 * draws 7 rows (one more while scrolling: the row above the first for a positive offset, the row below the last for a
 * negative one), updates the scroll bar and forwards the draw to every child widget (lbl_80390EE8 is the pointer to
 * member "virtual slot +0x1C").
 * Exact, from wip/fn_80240CD8.cpp (4 instructions short). Levers:
 *  - the first row index is a copy of the loaded `top`, not the same variable: the compiler does not look through the
 *    copy, so every use of the s16 in the unrolled advance loops is sign-extended again (`extsh r4,r29`);
 *  - locals declared in register order, with the child list's end pointer as an own local after the row position.
 * `__ptmf_scall` is fn_8028C178. Field names are guesses. */
#include "game/rS_8023FD30/types.h"

class Child {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void draw(void*);
};
struct ChildNode {
    ChildNode* prev;
    ChildNode* next;
    Child* val;
};
struct ItemNode {
    ItemNode* prev;
    ItemNode* next;
    void* val;
};
struct ScrollBar {
    u8 pad00[0x40];
    s16 total;
    s16 page;
    s16 pos;
};
struct Rect16 { s16 x0, y0, x1, y1; };
struct ListWin {
    void* vt;
    u8 pad04[0x12 - 4];
    s16 ix0, iy0, ix1, iy1; /* inner rectangle, set by fn_802419AC */
    u8 pad1A[4];
    s16 x, y; /* position of the first row */
    u8 pad22[0x44 - 0x22];
    ChildNode* childPrev; /* end node of the child list */
    ChildNode* childNext;
    u8 pad4C[4];
    ScrollBar* bar;
    u8 v54;
    u8 pad55;
    s16 cursor;
    s16 boxX, boxY;
    s16 top;
    u8 pad5E[2];
    f32 scroll;
    Rect16 clip;
    u32 count;
    ItemNode* last; /* end node of the item list */
    ItemNode* first;
};
/* Virtual methods of the window that the draw calls. */
class ListWinV {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(void*);
    virtual void draw(void*);
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void drawRow(int, s16, void*); /* fn_802409E4 */
    virtual void v38();
};

typedef void (Child::*ChildFn)(void*);
struct BoundFn {
    ChildFn fn;
    void* arg;
};

extern "C" {
extern ChildFn lbl_80390EE8;
void fn_801E2204(ListWin*, void*, void*);
void fn_801E2104(void*, void*);
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E720(f32);
void fn_8007E74C(void (*)(void*, void*), void*);
void fn_8007E7B4(void);
}

/* std::advance on a list iterator with an s16 distance. */
static inline ItemNode* advance(ItemNode* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) it = it->next;
    } else {
        for (; n < 0; n++) it = it->prev;
    }
    return it;
}
/* std::for_each with a bound member function. */
static inline BoundFn forEach(ChildNode* n, ChildNode* end, BoundFn f) {
    while (n != end) {
        (n->val->*f.fn)(f.arg);
        n = n->next;
    }
    return f;
}
/* A const getter: the scroll offset is loaded again by the compare after it, as in the original. */
static inline f32 getScroll(const ListWin* w) { return w->scroll; }
static inline int sign(s16 v) { return v < 0 ? -1 : v > 0; }
static inline void setBar(ScrollBar* bar, s16 total, s16 page, s16 pos) {
    bar->total = total;
    bar->page = page;
    bar->pos = pos;
}

extern "C" void fn_80240CD8(ListWin* w, void* ctx) {
    int off;
    ItemNode* it;
    s16 idx;
    int y;
    ChildNode* end;
    int x;
    s16 row;
    s16 rowEnd;

    ((ListWinV*)w)->v38();
    ((ListWinV*)w)->v18(ctx);
    s16 h = w->iy1 - w->iy0;
    s16 wd = w->ix1 - w->ix0;
    w->clip.x0 = 0;
    w->clip.y0 = 0;
    w->clip.x1 = wd;
    w->clip.y1 = h;
    fn_801E2204(w, &w->clip, &w->clip);
    fn_801E2204(w, &w->clip.x1, &w->clip.x1);
    fn_8007E154();
    fn_8007E720(-1.0f);
    fn_8007E74C(fn_801E2104, &w->clip);
    fn_8007E164();

    off = (int)getScroll(w);
    s16 top = w->top;
    if (w->scroll < 0.0f) {
        w->scroll += 7.5f;
        if (w->scroll >= -0.00000011920929f) w->scroll = 0.0f;
    } else if (w->scroll > 0.0f) {
        w->scroll -= 7.5f;
        if (w->scroll <= 0.00000011920929f) w->scroll = 0.0f;
    }

    s16 dir = sign(off);
    idx = top;
    if (dir > 0 && top >= 0) idx = top - 1;
    it = advance(w->first, idx);
    row = dir > 0 ? -1 : 0;
    rowEnd = dir < 0 ? 8 : 7;
    x = w->x;
    y = (s16)off + row * 0x1E;
    for (; row < rowEnd; row++, idx++) {
        if (idx >= w->count) break;
        ((ListWinV*)w)->drawRow(x, y + w->y, it->val);
        it = it->next;
        y += 0x1E;
    }
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E164();

    setBar(w->bar, w->count * 0x1E, 0xD2, w->top * 0x1E - off);
    BoundFn f;
    f.fn = lbl_80390EE8;
    f.arg = ctx;
    end = (ChildNode*)&w->childPrev;
    forEach(w->childNext, end, f);
}
