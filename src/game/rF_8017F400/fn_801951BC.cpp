#include "game/rF_8017F400/types.h"

/* Proposed name: FM_ResetCursor. Resets the bar colour, closes the cursor and ticks it once.
 * Matching notes: FM_SetSel stores the selection back into the cursor; the store is redundant here
 * and dropped, but it keeps `sel` a value of its own.
 * The bar colour is reset through a pointer to its own struct (register of the global). */

extern "C" {

/* colour state of the menu bar */
typedef struct BarColor {
    u8 cur;  /* 0x0 */
    u8 from; /* 0x1 */
    u8 to;   /* 0x2 */
    u8 pad3;
    s16 x4;
    u8 pad6[2];
    int left;  /* 0x8 */
    int total; /* 0xc */
} BarColor;

/* menu cursor */
typedef struct FMCursor {
    s16 x0;
    s16 x2;     /* state */
    s16 x4;     /* fade frames left */
    s16 x6;     /* menu x */
    s16 x8;     /* menu y */
    s16 xa;     /* x */
    s16 xc;     /* y */
    s16 xe;     /* move: from x */
    s16 x10;    /* move: from y */
    s16 x12;    /* move: to x */
    s16 x14;    /* move: to y */
    s16 x16;    /* move: frames left */
    s16 x18;    /* move: frames total */
    s16 sel;    /* 0x1a */
    f32 alpha;  /* 0x1c */
    void* win[2]; /* 0x20 */
} FMCursor;

/* menu/help-bar global, pointed to by lbl_804CB934 */
typedef struct HelpBar {
    u8 pad0[0x8C];
    BarColor color; /* 0x8c */
    u8 pad9c[0x488 - 0x9C];
    FMCursor cur; /* 0x488 */
} HelpBar;

extern HelpBar* lbl_804CB934;
extern char lbl_804CA440[8];
extern void* memset(void* p, int c, u32 n);
extern void* fn_80078CCC(u32 size, const char* tag, int arg); /* alloc */
extern void fn_8017918C(void* w, int x, int y);
extern void fn_801791D0(void* w, f32 v);
extern void fn_801791D8(void* w, int n);
extern void fn_8017920C(void* w, int a);
extern void* fn_8017948C(void* w, int type);
extern void fn_801795E8(void* w, int x);
extern f32 fn_8017F68C(int mode, f32 from, f32 to, f32 t, f32 d); /* interpolate */

static inline void FM_MoveRect(FMCursor* c, s16 x, s16 y, s16 w, s16 h)
{
    c->xe = c->xa;
    c->x10 = c->xc;
    c->x12 = x;
    c->x14 = y;
    c->x18 = h;
    c->x16 = w;
}

static inline void FM_SetSel(FMCursor* c, s16 sel, s16 t)
{
    c->sel = sel;
    FM_MoveRect(c, (c->x6 + 0x55) + sel * 0x73, c->x8 + 0x5C, t, t);
}

static inline void FM_ResetBarColor(BarColor* b, u8 color)
{
    b->from = b->cur;
    b->to = color;
    b->total = 0;
    b->left = 0;
    b->cur = color;
}

void fn_801951BC(void)
{
    FMCursor* c;
    int i;
    FMCursor* q2;
    FMCursor* q;
    int i2;
    int z;
    void* p;

    FM_ResetBarColor(&lbl_804CB934->color, 0);
    c = &lbl_804CB934->cur;
    c->x2 = 5;
    c->x16 = 0;
    c->xa = -1000;
    c->xc = -1000;
    if (c->x16 > 0) {
        c->x16--;
        c->xa = fn_8017F68C(4, c->xe, c->x12, c->x18 - c->x16, c->x18);
        c->xc = fn_8017F68C(4, c->x10, c->x14, c->x18 - c->x16, c->x18);
    }
    z = 0;
    switch (c->x2) {
    case 1:
        c->x2 = 2;
        c->x0 = 1;
        c->x4 = 5;
        c->x6 = 0x60;
        c->x8 = 0x34;
        c->xa = -1000;
        c->xc = -1000;
        c->alpha = 0.0f;
        q = c;
        for (i = 0; i < 2; q = (FMCursor*)((u8*)q + 4), i++) {
            p = fn_80078CCC(0x64, lbl_804CA440, 0);
            if (p != NULL) {
                p = fn_8017948C(p, 2);
            }
            q->win[0] = p;
            fn_8017918C(p, c->xa, c->xc);
            fn_801791D0(q->win[0], 107.0f);
            fn_8017920C(q->win[0], 0xFF);
        }
        fn_801791D8(c->win[0], 1);
        fn_801791D8(c->win[1], 2);
    case 2:
        if (--c->x4 <= 0) {
            c->x4 = 0;
            c->x2 = 3;
            FM_SetSel(c, c->sel, 0);
            c->xa = c->x12;
            c->xc = c->x14;
        }
        c->alpha = fn_8017F68C(0, 0.0f, 1.0f, 5 - c->x4, 5.0f);
        break;
    case 4:
        if (--c->x4 <= 0) {
            c->x4 = 0;
            c->x2 = 5;
        }
        c->alpha = fn_8017F68C(0, 1.0f, 0.0f, 5 - c->x4, 5.0f);
        break;
    case 5:
        q2 = c;
        for (i2 = 0; i2 < 2; q2 = (FMCursor*)((u8*)q2 + 4), i2++) {
            if (q2->win[0] != NULL) {
                fn_801795E8(q2->win[0], 1);
                q2->win[0] = (void*)z;
            }
        }
        memset(c, 0, 0x28);
        break;
    }
}

}
