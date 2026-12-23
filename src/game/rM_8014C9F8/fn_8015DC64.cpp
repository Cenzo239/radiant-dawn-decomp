/* fn_8015DC64: AI script command. Walk to the tile found by fn_8016D5D4 and, once there, use action
 * 0x37 or 0x3B (chosen by argument c) on the first tile of the target list.
 *
 * What made it exact: every global read through its own typed member (no AiAct pointer local and no
 * address cast for the target), which puts the action's address last in the saved registers, and s8
 * coordinates in the prototype of fn_80160508, which order the extsb of the call's arguments. */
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
extern TileEntry* fn_800CFD18(TileList*, int);
extern void fn_80129550(Unit*, int);
extern void fn_80160508(u8, Unit*, s8, s8, int, int, int);
extern void fn_80164938(Unit*, u32);
extern int fn_8016D11C(Unit*);
extern u32 fn_8016D5D4(Unit*, int, int, s16*, s16*);
extern void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);

#pragma use_lmw_stmw on
void fn_8015DC64(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    int act;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    lbl_804183F0.res[c->a] = 0;
    if (fn_8016D5D4(u, 0, c->c, &x, &y) != 0) {
        if (fn_8016D5D4(u, 1, c->c, &x2, &y2) != 0) {
            x = x2;
            y = y2;
        }
        u32 fl = c->fl;
        fn_8016F94C(u, x, y, 1, fn_8016D11C(u), !(fl & 4), (fl >> 1) & 1, -1);
        act = 0x3B;
        if (c->c != 0) {
            act = 0x37;
        }
        if (x == lbl_803CA870.x && y == lbl_803CA870.y) {
            if (lbl_803E7320.n > 0) {
                lbl_804183F0.res[c->a] = 8;
                s8 ty = fn_800CFD18(&lbl_803E7320, 0)->y;
                fn_80160508(act, lbl_803CA870.tgt,fn_800CFD18(&lbl_803E7320, 0)->x, ty, -1, 0, 0);
            } else {
                lbl_804183F0.res[c->a] = 9;
            }
        } else if (lbl_803CA870.action == 1) {
            fn_80164938(u, act);
        }
    } else {
        lbl_804183F0.res[c->a] = 9;
    }
    fn_80129550(u, lbl_804CB8B4);
}
}
