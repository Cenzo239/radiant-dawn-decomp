/* fn_8016FEE8 (0x6C0): AI: move `u` toward (x_, y_) without ending up within reach of the units accepted by `f` (names
 * guessed). Looks at the free tiles within `rng` steps, skips those that some accepted unit is `r` steps away from or
 * less, and takes the one with the lowest path cost to the goal, the least dangerous (fn_801676D8) among equals. The
 * tile has to be closer than where the unit stands, with a danger of at most `thr`. With `f9` set there are two
 * fallbacks: the cheapest tile further away (cx, cy), then the least dangerous one above `thr` (ax, ay).
 * Sibling of fn_8016F488 and fn_8016FA34.
 *
 * Shape:
 * - the tile counters are `long` and the radius `int`. Only that mix makes the compiler step `x + r` and `y + r` next
 *   to the counters. With one type for both, or a `long` radius, it adds them up for each tile (10 instructions less);
 * - all grids of the tile are read through accessors on the plain global. With some of them read directly the column
 *   offset is computed twice, with all of them direct two address registers are swapped;
 * - the locals are declared in the order of their stack slots and set there, with an `int` start cost: this puts
 *   `bd = 0xFFFF` between the sign extensions of ux and uy. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
void fn_80165B48(int, int, Unit*, int, int);
void fn_80165CB0(int, int, Unit*, int, int);
void fn_80165AD4(int, int, int, u8*, int, int);
s8 fn_8012408C(Unit*);
int fn_801658E4(Unit*, s8, s8);
u16 fn_801676D8(int, int);
int fn_80165818(void);
void fn_801148CC(Map*, int);
}
static inline u8 UnitAt(int x, int y) { return lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]; }
static inline s8 B5At(int x, int y) { return lbl_803EC898.b5S[(s8)x + (s8)y * 0x40]; }
static inline s16 CostAt(int x, int y) { return lbl_803EC898.costS[(s8)x + (s8)y * 0x40]; }
static inline s16 Cost2At(int x, int y) { return lbl_803EC898.cost2S[(s8)x + (s8)y * 0x40]; }
static inline s16 CurAt(int x, int y) { return lbl_803EC898.curS[(s8)x + (s8)y * 0x40]; }
/* path cost between the goal and the unit, 0x7FFF when the goal is not in its range grid */
static inline int StartCost(Unit* u, int x, int y) {
    if (CostAt(x, y) < 0) {
        return 0x7FFF;
    }
    return Cost2At(u->x, u->y);
}
extern "C" void fn_8016FEE8(Unit* u, int x_, int y_, Filter* f, int r, u8 act, u16 thr, int fl, u8 f9, int rng) {
    if (fl) {
        fn_80165B48(x_, y_, u, 7, lbl_803EC898.w * lbl_803EC898.h);
    } else {
        fn_80165CB0(x_, y_, u, 7, lbl_803EC898.w * lbl_803EC898.h);
    }
    s16 d = StartCost(u, x_, y_); /* best tile: path cost, danger, position */
    s16 d24 = -1;
    s16 bx = -1;
    s16 by;
    u16 bd = 0xFFFF; /* least dangerous tile above `thr` */
    s16 ax;
    s16 ay;
    s16 b22 = 0x7FFF; /* cheapest tile further away than the start */
    s16 cx;
    s16 cy;
    int ux = u->x;
    int uy = u->y;
    int x0;
    int x1;
    int y1;
    long y;
    long x;
    if (rng < 0) {
        rng = fn_8012408C(u);
    }
    x0 = ux - rng;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y = uy - rng;
    if (y < lbl_803EC898.y0) {
        y = lbl_803EC898.y0;
    }
    x1 = ux + rng;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + rng;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            if (rng >= ABS(ux - x) + ABS(uy - y)) {
                if (CostAt(x, y) >= 0 && B5At(x, y) == 0 && !fn_801658E4(u, (s8)x, (s8)y)) {
                    u8 t = UnitAt(x, y);
                    if ((t == 0 || t == u->tid) && Cost2At(x, y) >= 0) {
                        int ok = 1;
                        int xx0;
                        int xx1;
                        int yy1;
                        int yy;
                        int xx;
                        xx0 = x - r;
                        if (xx0 < lbl_803EC898.x0) {
                            xx0 = lbl_803EC898.x0;
                        }
                        yy = y - r;
                        if (yy < lbl_803EC898.y0) {
                            yy = lbl_803EC898.y0;
                        }
                        xx1 = x + r;
                        if (xx1 > lbl_803EC898.x1 - 1) {
                            xx1 = lbl_803EC898.x1 - 1;
                        }
                        yy1 = y + r;
                        if (yy1 > lbl_803EC898.y1 - 1) {
                            yy1 = lbl_803EC898.y1 - 1;
                        }
                        for (; yy <= yy1; yy++) {
                            for (xx = xx0; xx <= xx1; xx++) {
                                if (r >= ABS(x - xx) + ABS(y - yy)) {
                                    u8 t2 = UnitAt(xx, yy);
                                    if (t2 && f->check(UnitGet(t2))) {
                                        fn_801148CC(&lbl_803EC898, fn_80165818());
                                        fn_80165AD4(xx, yy, 0, u->team, 0xC, lbl_803EC898.w * lbl_803EC898.h);
                                        if (CurAt(x, y) <= r) {
                                            ok = 0;
                                            break; /* leaves this row only, as in the original */
                                        }
                                    }
                                }
                            }
                        }
                        if (ok) {
                            if (thr < fn_801676D8((s8)x, (s8)y)) {
                                if (bd > fn_801676D8((s8)x, (s8)y)) {
                                    bd = fn_801676D8((s8)x, (s8)y);
                                    ax = x;
                                    ay = y;
                                }
                            } else {
                                s16 c = Cost2At(x, y);
                                if (d < c) {
                                    if (b22 > c) {
                                        b22 = c;
                                        cx = x;
                                        cy = y;
                                    }
                                } else if (c < d || fn_801676D8((s8)x, (s8)y) < d24) {
                                    d = Cost2At(x, y);
                                    d24 = fn_801676D8((s8)x, (s8)y);
                                    bx = x;
                                    by = y;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (bx != -1) {
        fn_80160610(act, (s8)bx, (s8)by, 0, (s8)bx, (s8)by, -1, 0, 0);
    } else if (f9 && b22 != 0x7FFF) {
        fn_80160610(act, (s8)cx, (s8)cy, 0, (s8)cx, (s8)cy, -1, 0, 0);
    } else if (f9 && bd != 0xFFFF) {
        fn_80160610(act, (s8)ax, (s8)ay, 0, (s8)ax, (s8)ay, -1, 0, 0);
    }
}
