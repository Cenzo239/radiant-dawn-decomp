/* fn_8015D59C: AI script command. Search an attack (fn_80152C20) with the unit filter picked by argument
 * x (0: no name; otherwise by name, with one of two filters depending on flag 1) and argument c as the
 * second filter's value, then walk toward the target found. While the search runs, if byte 0x16 of the
 * current action is set, the unit's move bonus is raised by its move minus Unit 0x3BB. After the walk
 * the command counts as done only when the resulting action is 1.
 *
 * What made it exact: lbl_803CA870 is read only through real members, so its address is built again
 * after the search instead of being kept; Unit 0x3BB is a u8 converted to s8 (lbz r0 / extsb r29,r0);
 * and the last block goes through a named AiCfg pointer, declared right after s, which gives the
 * saved registers together with the declaration order x, y, fl, d. */
#include "game/rM_8014C9F8/types.h"
#pragma auto_inline off

struct Unit {
    u8 pad0[0x102];
    s8 x;           /* 0x102 */
    s8 y;           /* 0x103 */
    u8 pad104[0x116 - 0x104];
    s8 bonus;       /* 0x116: added to the unit's move */
    u8 pad117[0x3B4 - 0x117];
    u32 w3B4;       /* 0x3B4 */
    u8 pad3B8[3];
    u8 b3BB;        /* 0x3BB: a move value read as s8; u8 in rH_80112B48/unit.h too */
};

/* The current script command, lbl_804CB8B8. */
struct AiCmd {
    int op;      /* 0x00 */
    int a;       /* 0x04 */
    int b;       /* 0x08 */
    int c;       /* 0x0C */
    int d;       /* 0x10 */
    u32 fl;      /* 0x14 */
    int x;       /* 0x18 */
};

/* lbl_803CA870: the action the AI will take. */
struct AiAct {
    Unit* unit;  /* 0x00 */
    Unit* tgt;   /* 0x04 */
    u8 pad8[4];
    u8 action;   /* 0x0C */
    u8 padD[9];
    s8 b16;      /* 0x16 */
    u8 pad17[0x130 - 0x17];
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

/* Unit filters: a vtable and the unit, then their own arguments. */
struct Fn2 {
    void* vt;
    Unit* u;
};
struct Fn3x {
    void* vt;
    Unit* u;
    int v;
};
struct Fn4 {
    void* vt;
    Unit* u;
    int x;
    u8 k;
};
static inline void Fn2Set(Fn2* f, void* vt, Unit* u) {
    f->u = u;
    f->vt = vt;
}
static inline void Fn3Set(Fn3x* f, void* vt, Unit* u, int v) {
    f->u = u;
    f->vt = vt;
    f->v = v;
}
static inline void Fn4Set(Fn4* f, void* vt, Unit* u, int x, u8 k) {
    f->u = u;
    f->vt = vt;
    f->x = x;
    f->k = k;
}

extern "C" {
extern AiCmd* lbl_804CB8B8;
extern int lbl_804CB8B4;
extern AiAct lbl_803CA870;
extern AiCfg lbl_804183F0;
extern u8 lbl_80387208[];
extern u8 lbl_803872B8[];
extern u8 lbl_803872C8[];
extern u8 lbl_80387308[];
extern s8 fn_8012408C(Unit*);
extern int fn_8016D11C(Unit*);
extern void fn_80129550(Unit*, int);
extern u8 fn_80152C20(void*, void*, int);
extern void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);

#pragma use_lmw_stmw on
void fn_8015D59C(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        Fn4 f3;
        Fn4 f2;
        Fn3x g;
        Fn2 f1;
        void* s;
        AiCfg* cfg;
        int m;
        s8 x;
        s8 y;
        u32 fl;
        s16 d;
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, c->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, c->x, 1);
        if (c->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (c->fl & 1) {
                s = &f2;
            }
        }
        d = 0;
        if (lbl_803CA870.b16 != 0) {
            m = (s8)u->b3BB;
            d = fn_8012408C(u) - m;
            u->bonus = d + u->bonus;
        }
        Fn3Set(&g, lbl_80387208, u, c->c);
        fn_80152C20(s, &g, 0xF);
        if (lbl_803CA870.b16 != 0) {
            u->bonus -= d;
        }
        cfg = &lbl_804183F0;
        if (cfg->done != 0) {
            fl = c->fl;
            Unit* t = lbl_803CA870.tgt;
            x = t->x;
            y = t->y;
            fn_8016F94C(u, x, y, 1, fn_8016D11C(u), !(fl & 4), (fl >> 1) & 1, -1);
            if (lbl_803CA870.action != 1) {
                cfg->done = 0;
            }
        }
    }
    fn_80129550(u, lbl_804CB8B4);
}
}
