/* fn_8015BD44: AI script command CP_RANDOMMOVE: go to one of the free tiles in reach that are safe enough, the one with the
 * best random roll. What makes it match: the danger of a tile is the (u16) of the call, kept in an int. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

#define ABS(a) ((a) < 0 ? -(a) : (a))

extern "C" {

extern int lbl_804CB8B4;
extern int fn_80089C88(int); /* random number below n */
extern void fn_80129550(Unit*, int);
extern int fn_801658E4(Unit*, s8, s8);
extern u32 fn_801676D8(int, int); /* danger of a tile */
extern int fn_8016D11C(Unit*);

#pragma use_lmw_stmw on
void fn_8015BD44(Unit* u) {
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        s16 bx;
        s16 by;
        s16 best;
        int x0;
        int cx;
        int cy;
        int r;
        int y;
        int x1;
        int y1;
        int y0;
        int x;
        fn_80165F94(u, 6, -1);
        best = -1;
        cx = u->x;
        cy = u->y;
        r = fn_8012408C(u);
        x0 = cx - r;
        if (x0 < lbl_803EC898.x0) {
            x0 = lbl_803EC898.x0;
        }
        y0 = cy - r;
        if (y0 < lbl_803EC898.y0) {
            y0 = lbl_803EC898.y0;
        }
        x1 = cx + r;
        if (x1 > lbl_803EC898.x1 - 1) {
            x1 = lbl_803EC898.x1 - 1;
        }
        y1 = cy + r;
        if (y1 > lbl_803EC898.y1 - 1) {
            y1 = lbl_803EC898.y1 - 1;
        }
        for (y = y0; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                if (r >= ABS(cx - x) + ABS(cy - y)) {
                    if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 &&
                        lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 &&
                        fn_801658E4(u, x, y) == 0 &&
                        lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40] == 0) {
                        int cost = (u16)fn_801676D8((s8)x, (s8)y);
                        if (fn_8016D11C(u) >= cost) {
                            s16 v = fn_80089C88(0x7FFF);
                            if (v >= best) {
                                bx = x;
                                by = y;
                                best = v;
                            }
                        }
                    }
                }
            }
        }
        if (best != -1) {
            fn_80160610(1, (s8)bx, (s8)by, NULL, (s8)bx, (s8)by, -1, 0, 0);
        }
    }
    fn_80129550(u, lbl_804CB8B4);
}

}
