/* fn_8016A9BC: AI: number of units that need healing (bit 0 of w3B4) at a distance of `a` to `r` from (x, y), other than
 * the unit's enemies (names guessed). */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))

extern "C" {
int fn_801658E4(Unit*, s8, s8);
void fn_80114B44(Map*, int, int);
void fn_80114888(Map*, int);
void fn_80116BD0(Map*, int, int, int, int);
}

static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)fn_8010E398(a->team, b->team) == w;
}

extern "C" int fn_8016A9BC(Unit* u, int x, int y, int a, int r) {
    int n = 0;
    int x0, y0, x1, y1, yy;
    fn_80114888(&lbl_803EC898, 7);
    fn_80114B44(&lbl_803EC898, 0xC, -1);
    fn_80116BD0(&lbl_803EC898, (s8)x, (s8)y, (s8)r, 1);
    fn_80116BD0(&lbl_803EC898, (s8)x, (s8)y, (s8)(a - 1), -1);
    fn_80114888(&lbl_803EC898, 6);
    x0 = x - r;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y0 = y - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = x + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = y + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(x - xx) + ABS(y - yy) && lbl_803EC898.cost2S[(s8)xx + (s8)yy * 0x40] >= 0 && lbl_803EC898.b5S[(s8)xx + (s8)yy * 0x40] == 0 && !fn_801658E4(0, (s8)xx, (s8)yy) && lbl_803EC898.ter[0][(s8)xx + (s8)yy * 0x40]) {
                Unit* v = UnitGet(lbl_803EC898.ter[0][(s8)xx + (s8)yy * 0x40]);
                if (!SameT(u, v, 1) && (v->w3B4 & 1)) {
                    n++;
                }
            }
        }
    }
    return n;
}
