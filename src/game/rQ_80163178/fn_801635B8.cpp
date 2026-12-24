/* fn_801635B8: AI: use the best healing item that `u` carries, on the spot or from a better tile (fn_8016DF74).
 * Names are guesses. Shape: the search for the item's slot is written out, with its pointer w as a local of the function. */
#include "game/rQ_80163178/u_80163178.h"
#pragma use_lmw_stmw on

extern "C" {

int fn_8012BC2C(Unit*, void*); /* can the unit use the item? */
u32 fn_8016DF74(Unit*, int, void*, void*);
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
Inv* fn_801633C0(Unit* u, Inv* a, Inv* b);

u32 fn_801635B8(Unit* u, int a) {
    void* item;
    Inv* p;
    s16 x;
    Inv* base;
    Inv* best;
    s16 y;
    Inv* w;
    int i;
    int idx;
    best = 0;
    base = u->inv;
    for (p = base, i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (fn_8012BC2C(u, p->item) && p->item[0x12] == 0xE && p->item[0x14] == 0x81) {
            best = !best ? p : fn_801633C0(u, best, p);
        }
    }
    if (best) {
        for (idx = 0, w = base; idx < 7; idx++, w++) {
            if (best == w) break;
        }
        x = u->x;
        y = u->y;
        if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
            fn_8016DF74(u, a, &x, &y);
        }
        fn_80160610(4, (s8)x, (s8)y, u, (s8)x, (s8)y, idx, 0, 0);
        item = best->item;
        u->h3BE = (s8)ItemHeal(u, item);
    }
    return best != 0;
}

}
