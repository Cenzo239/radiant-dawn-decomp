/* fn_8015FCAC: AI, second move of a unit that has already acted (names guessed). The unit's action is armed again
 * (fn_800453CC, fn_800453FC), then its AI script of slot 2 runs one command per call until a call returns 1. After
 * 256 retries, or at once if fn_8016D0B0 says so, a command of that slot's default script runs instead. Meanwhile
 * the difference between the action's byte 0x15 and the unit's move is kept in Unit 0x3BB and added to the unit's
 * move bonus, which makes that byte the unit's move; at the end the bonus is taken back and 0x3BB cleared.
 *
 * What made it exact: the retry loop is in an inline (as in fn_80160018), so its counter is coloured before the
 * function's own locals; `move` is declared before `d`, which keeps them in two registers; and the bonus is set as
 * `d + bonus` (a += swaps the operands of the add). */
#include "game/rM_8014C9F8/types.h"
#pragma auto_inline off

struct Unit {
    u8 pad0[0x116];
    s8 bonus;       /* 0x116: added to the unit's move */
    u8 pad117[0x3BB - 0x117];
    u8 b3BB;        /* 0x3BB: a move value read as s8 */
};

/* lbl_803CA870: the action the AI will take. */
struct AiAct {
    Unit* unit;  /* 0x00 */
    u8 pad4[0x11];
    u8 b15;      /* 0x15 */
    u8 pad16[0x130 - 0x16];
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

extern "C" {
extern AiAct lbl_803CA870;
extern AiCfg lbl_804183F0;
extern void fn_800453CC(AiAct*);
extern void fn_800453FC(AiAct*);
extern s8 fn_8012408C(Unit*);    /* the unit's move */
extern u8 fn_80158EE0(Unit*);    /* AI script slot 2: runs a command of the default script */
extern u32 fn_80159244(Unit*);   /* AI script slot 2: runs the unit's next command, 1 to stop */
extern int fn_8016D0B0(Unit*);

static inline void ThinkAgain(Unit* u) {
    int i;
    if (fn_8016D0B0(u) != 0) {
        fn_80158EE0(u);
    } else {
        i = 0;
        for (;;) {
            if (fn_80159244(u) == 1) {
                break;
            }
            if (i > 0xFF) {
                fn_80158EE0(u);
                break;
            }
            i++;
        }
    }
}

void fn_8015FCAC(void) {
    Unit* u = lbl_803CA870.unit;
    u8 move;
    int d;
    lbl_804183F0.done = 0;
    fn_800453CC(&lbl_803CA870);
    fn_800453FC(&lbl_803CA870);
    move = lbl_803CA870.b15;
    d = move - fn_8012408C(u);
    u->bonus = d + u->bonus;
    u->b3BB = d;
    if (!(lbl_804183F0.flags & 4)) {
        ThinkAgain(u);
    }
    u->bonus -= d;
    u->b3BB = 0;
}
}
