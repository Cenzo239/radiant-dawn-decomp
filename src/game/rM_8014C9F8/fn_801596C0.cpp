/* fn_801596C0: AI script command. If fn_8016D1DC accepts action c at the chosen tile, use it: on that
 * tile, or with flag 0x10 on the current tile of the target list that fn_8016D1DC filled. Result slot a
 * becomes 0, or 9 when the action is not possible there.
 *
 * What made it exact: the target tile is a pair of its own (tx = x; ty = y; then replaced under the
 * flag), passed to s8 parameters. A definition that is a copy of another variable keeps the sign
 * extension after the join (extsb r5,r28; extsb r6,r27); assigning x and y again folds it to mr. */
#include "game/rM_8014C9F8/types.h"
#pragma auto_inline off

struct Unit;

/* The current script command, lbl_804CB8B8. */
struct AiCmd {
    int op;      /* 0x00 */
    int a;       /* 0x04 */
    int b;       /* 0x08 */
    int c;       /* 0x0C */
    int d;       /* 0x10 */
    u32 fl;      /* 0x14 */
};

/* lbl_803CA870: the action the AI will take. */
struct AiAct {
    Unit* unit;  /* 0x00 */
    Unit* tgt;   /* 0x04 */
    u8 pad8[4];
    u8 action;   /* 0x0C */
    u8 padD[4];
    s8 x;        /* 0x11 */
    s8 y;        /* 0x12 */
    u8 pad13[0x130 - 0x13];
};

/* lbl_804183F0: AI state. */
struct AiCfg {
    u8 b0;       /* 0x00 */
    u8 b1;       /* 0x01 */
    u8 flags;    /* 0x02 */
    u8 pad3[5];
    int op;      /* 0x08 */
    int padC;
    int res[0x87]; /* 0x10 */
    u8 done;     /* 0x22C */
    u8 pad22D[0x250 - 0x22D];
};

/* lbl_803E7320: the target tiles; layout from rK_800CF8BC/types.h. */
struct TileEntry {
    s8 x;        /* 0x00 */
    s8 y;        /* 0x01 */
    u8 unit;     /* 0x02 */
    u8 pad3[0x24 - 3];
};
struct TileList {
    int n;       /* 0x00 */
    int cur;     /* 0x04 */
    TileEntry e[128]; /* 0x08 */
};

extern "C" {
extern AiCmd* lbl_804CB8B8;
extern int lbl_804CB8B4;
extern AiAct lbl_803CA870;
extern AiCfg lbl_804183F0;
extern TileList lbl_803E7320;
extern TileEntry* fn_800CFD3C(TileList*);
extern int fn_8016D1DC(s8, s8, int, int);
extern void fn_80129550(Unit*, int);
extern void fn_80160508(u8, Unit*, s8, s8, int, int, int);

#pragma use_lmw_stmw on
void fn_801596C0(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    int act;
    int x = lbl_803CA870.x;
    int y = lbl_803CA870.y;
    lbl_804183F0.res[c->a] = 0;
    act = c->c;
    if (fn_8016D1DC(x, y, act, (c->fl >> 4) & 1) != 0) {
        int tx = x;
        int ty = y;
        if (c->fl & 0x10) {
            tx = fn_800CFD3C(&lbl_803E7320)->x;
            ty = fn_800CFD3C(&lbl_803E7320)->y;
        }
        fn_80160508(act, u, tx, ty, -1, 0, 0);
    } else {
        lbl_804183F0.res[c->a] = 9;
    }
    fn_80129550(u, lbl_804CB8B4);
}
}
