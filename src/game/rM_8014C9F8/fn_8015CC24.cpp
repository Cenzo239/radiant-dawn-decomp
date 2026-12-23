/* fn_8015CC24: AI script command. Walk a patrol route. Argument x points at a list of s16 x, y points
 * ended by a negative x; the unit keeps the index of its next point. Argument c (low half) is the
 * movement to spend, the unit's own range when negative. Each pass walks toward the next point with the
 * movement left; a pass that ends within a tiles of the point selects the next one (the first one after
 * the last) and goes on until the movement runs out. The tile reached becomes the action's position.
 *
 * What made it exact: the movement is set through a ternary (k < 0 ? range : k), which keeps the sign
 * extension at the join (extsb r0 / extsh r23,r0; an if that assigns k folds it), and |v| is an inline
 * ternary instead of the __abs intrinsic. */
#include "game/rM_8014C9F8/types.h"
#pragma auto_inline off

struct Unit {
    u8 pad0[0x102];
    s8 x;           /* 0x102 */
    s8 y;           /* 0x103 */
    u8 pad104[0x3B4 - 0x104];
    u32 w3B4;       /* 0x3B4 */
    u16 step;       /* 0x3B8: next point of the patrol route */
    u8 pad3BA[0x3D0 - 0x3BA];
    u8 path[0x20];  /* 0x3D0: moves, ended by 0x40 */
};

/* The current script command, lbl_804CB8B8. */
struct AiCmd {
    int op;      /* 0x00 */
    int a;       /* 0x04 */
    int b;       /* 0x08 */
    int c;       /* 0x0C */
    int d;       /* 0x10 */
    u32 fl;      /* 0x14 */
    s16* x;      /* 0x18 */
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

/* The battle map, lbl_803EC898; layout from ai.h. */
struct Map {
    u8 pad0[0x710E];
    s16 cost[0x1000]; /* 0x710E: movement spent to reach each tile */
    u8 pad910E[0x15194 - 0x910E];
};

static inline int Abs(int v) { return v < 0 ? -v : v; }

extern "C" {
extern AiCmd* lbl_804CB8B8;
extern int lbl_804CB8B4;
extern AiAct lbl_803CA870;
extern AiCfg lbl_804183F0;
extern Map lbl_803EC898;
extern s8 fn_8012408C(Unit*);
extern int fn_8016D11C(Unit*);
extern u8* fn_80116294(Map*, u8*, int, int, int);
extern void fn_80129550(Unit*, int);
extern void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
extern void fn_8016FA34(int, int, Unit*, int, int, int, u16, int, int, int);

static inline void ActS(u8 a, s8 x, s8 y) { fn_80160610(a, x, y, NULL, x, y, -1, 0, 0); }

#pragma use_lmw_stmw on
void fn_8015CC24(Unit* u) {
    u32 fl;
    AiCmd* c = lbl_804CB8B8;
    u8* path;
    s16* pts;
    s16 mv;
    int x;
    int y;
    BOOL moved;
    int tx;
    int ty;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        path = u->path;
        pts = c->x;
        s16 k = c->c;
        mv = k < 0 ? fn_8012408C(u) : k;
        moved = 0;
        x = u->x;
        y = u->y;
        do {
            fl = c->fl;
            tx = pts[u->step * 2];
            ty = pts[u->step * 2 + 1];
            fn_8016FA34(x, y, u, tx, ty, 1, fn_8016D11C(u), !(fl & 4), (fl >> 1) & 1, mv);
            if (lbl_804183F0.done == 0) {
                break;
            }
            s16 ox = x;
            s16 oy = y;
            x = lbl_803CA870.x;
            y = lbl_803CA870.y;
            moved = 1;
            if (ox == x && oy == y) {
                break;
            }
            fn_80116294(&lbl_803EC898, path, x, y, 0x20);
            while (*path != 0x40) {
                path++;
            }
            if (Abs(tx - x) + Abs(ty - y) > c->a) {
                break;
            }
            u16 next = u->step + 1;
            if (pts[next * 2] < 0) {
                next = 0;
            }
            u->step = next;
            mv -= lbl_803EC898.cost[x + y * 0x40];
        } while (mv > 0);
        if (moved) {
            ActS(lbl_803CA870.action, x, y);
        }
    }
    fn_80129550(u, lbl_804CB8B4);
}
}
