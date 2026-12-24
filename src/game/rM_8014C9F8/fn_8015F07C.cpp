/* fn_8015F07C: AI script command CP_CHECKDISTANCE: result b is the lowest cost of a way to a free tile within a tiles of the
 * tile c (x << 16 | y), -1 if there is none. The bits 0x7000000 in Unit 0x3B4, which keep a unit where it is, are off while
 * the costs are made (Mark).
 * What makes it match: cx is (s16)((s32)p >> 16), a cast that is coloured early, and cy an s16 local; the state is saved and
 * put back in an inline (Mark), so the saved bits share a register with the map; the result's number is read into a local
 * before -1 or the cost is chosen. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

#define ABS(a) ((a) < 0 ? -(a) : (a))

extern "C" {

extern int lbl_804CB8B4;
extern void fn_80129550(Unit*, int);
extern int fn_801658E4(Unit*, s8, s8);
extern void fn_80165E18(Unit*, int, int);

#pragma use_lmw_stmw on
static inline void Mark(Unit* u, AiCmd* c) {
    u32 f = u->w3B4;
    u32 fm;
    u->w3B4 = f & ~0x7000000;
    fm = f & 0x7000000;
    if (c->fl & 4) {
        fn_80165F94(u, 6, lbl_803EC898.w * lbl_803EC898.h);
    } else {
        fn_80165E18(u, 6, lbl_803EC898.w * lbl_803EC898.h);
    }
    u->w3B4 |= fm;
}
void fn_8015F07C(Unit* u) {
    int cx;
    AiCmd* c = lbl_804CB8B8;
    s16 cy;
    s16 best;
    int r;
    int x0;
    int x1;
    int y1;
    int y;
    int x;
    u32 p;
    lbl_804183F0.res[c->b] = 0;
    p = c->c;
    cx = (s16)((s32)p >> 16);
    cy = (s16)(p & 0xFFFF);
    Mark(u, c);
    best = 0x7FFF;
    {
        r = (s16)c->a; r = (int)(unsigned)r;
        x0 = cx - r;
        if (x0 < lbl_803EC898.x0) {
            x0 = lbl_803EC898.x0;
        }
        y = cy - r;
        if (y < lbl_803EC898.y0) {
            y = lbl_803EC898.y0;
        }
        x1 = cx + r;
        if (x1 > lbl_803EC898.x1 - 1) {
            x1 = lbl_803EC898.x1 - 1;
        }
        y1 = cy + r;
        if (y1 > lbl_803EC898.y1 - 1) {
            y1 = lbl_803EC898.y1 - 1;
        }
        for (; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                if (r >= ABS(cx - x) + ABS(cy - y)) {
                    if (((s16*)lbl_803EC898.cur)[(s8)x + (s8)y * 0x40] >= 0 &&
                        lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 &&
                        fn_801658E4(NULL, x, y) == 0) {
                        s16 t = ((s16*)lbl_803EC898.cur)[(s8)x + (s8)y * 0x40];
                        if (t < best) {
                            best = t;
                        }
                    }
                }
            }
        }
    }
    {
        int n = c->b;
        int k = -1;
        if (best != 0x7FFF) {
            k = best;
        }
        lbl_804183F0.res[n] = k;
    }
    fn_80129550(u, lbl_804CB8B4);
}

}
