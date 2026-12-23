/* fn_8015B1C4: AI script command. Walk toward the fixed tile packed in argument c (x in the high half,
 * y in the low half). With flag 1, every tile within a steps of it where the unit could stop is closed
 * first (movement cost -1), so the unit stays outside that radius. Result slot 0 becomes 8 when the
 * chosen tile lies within the radius, or 2 when fn_80170C48 accepts the step from the fixed tile to it.
 *
 * What made it exact: cx, cy and r are s16 (an int cx is coloured after the loops' temporaries), and
 * the chosen tile is read into two int locals, y first, shared by the distance test and the call. */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

#define ABS(a) ((a) < 0 ? -(a) : (a))

/* The current script command, lbl_804CB8B8. */
struct AiCmd {
    int op;      /* 0x00 */
    int a;       /* 0x04 */
    int b;       /* 0x08 */
    int c;       /* 0x0C */
    int d;       /* 0x10 */
    u32 fl;      /* 0x14 */
    u32 x;       /* 0x18 */
    u32 y;       /* 0x1C */
    u32 z;       /* 0x20 */
    u32 w;       /* 0x24 */
};

extern "C" {
extern AiCmd* lbl_804CB8B8;
extern int lbl_804CB8B4;
extern void fn_80129550(Unit*, int);
extern int fn_801658E4(Unit*, s8, s8);
extern int fn_8016D11C(Unit*);
extern void fn_8016EFC8(Unit*, int, int, int, u16, int, int, int);
extern int fn_80170C48(int, int, int, int);

#pragma use_lmw_stmw on
void fn_8015B1C4(Unit* u) {
    s16 cx;
    AiCmd* c = lbl_804CB8B8;
    s16 cy;
    s16 r;
    int x0;
    int x1;
    int y1;
    int y;
    int x;
    u32 fl;
    lbl_804183F0.res[0] = 0;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        fl = c->fl;
        cx = c->c >> 16;
        cy = c->c & 0xFFFF;
        if (fl & 1) {
            fn_80165F94(u, 6, -1);
            r = c->a;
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
                        if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 &&
                            lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 &&
                            fn_801658E4(u, x, y) == 0) {
                            lbl_803EC898.costS[(s8)x + (s8)y * 0x40] = -1;
                        }
                    }
                }
            }
            fl = c->fl;
            fn_8016EFC8(u, cx, cy, 1, fn_8016D11C(u), !(fl & 4), (fl >> 1) & 1, -1);
        } else {
            fn_8016F94C(u, cx, cy, 1, fn_8016D11C(u), !(fl & 4), (fl >> 1) & 1, -1);
        }
        if (lbl_804183F0.done != 0) {
            int ay = lbl_803CA870.y;
            int ax = lbl_803CA870.x;
            if (ABS(cx - ax) + ABS(cy - ay) <= c->a) {
                lbl_804183F0.res[0] = 8;
            } else if (fn_80170C48(cx, cy, ax, ay)) {
                lbl_804183F0.res[0] = 2;
            }
        }
    }
    fn_80129550(u, lbl_804CB8B4);
}
}
