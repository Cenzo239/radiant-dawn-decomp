/* fn_80169B20: AI: the best of the four tiles next to (x, y) for the unit: free or its own, inside its move range, passed
 * by `f` and with a threat value of at most `lim`; the score is fn_8015804C (names guessed). Returns whether there is one.
 * symcheck: (b) block 4: operands of an inequality test the other way round (cmplw), tested by bne only (clean with --eqsym).
 * Shape: px before py, and a u8 accessor for the comparison of the unit id. */
#include "game/rQ_80163178/common.h"

extern "C" {
u16 fn_801676D8(int, int); /* threat value of a tile */
int fn_8015804C(Unit*, int, int);

extern const s16 lbl_8036B218[4][2]; /* x, y offsets of the four neighbours */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
const s16 lbl_8036B218[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
#endif
}

static inline u8 Tid(Unit* u) { return u->tid; }

extern "C" BOOL fn_80169B20(Unit* u, u16 lim, s16 x, s16 y, Filter* f, s16* ox, s16* oy) {
    const s16* d = lbl_8036B218[0];
    Map* m = &lbl_803EC898;
    s16 px;
    s16 py;
    int best = 0x80000000;
    int i;
    int s;
    for (i = 0; i < 4; i++, d += 2) {
        px = x + d[0];
        py = y + d[1];
        if (m->curS[(s8)px + (s8)py * 0x40] >= 0 && m->b5S[(s8)px + (s8)py * 0x40] == 0) {
            if ((m->ter[0][(s8)px + (s8)py * 0x40] == 0 || m->ter[0][(s8)px + (s8)py * 0x40] == Tid(u)) && f->at(0, px, py) && lim >= fn_801676D8((s8)px, (s8)py)) {
                s = fn_8015804C(u, px, py);
                if (best < s) {
                    *ox = px;
                    best = s;
                    *oy = py;
                }
            }
        }
    }
    return best != 0x80000000;
}
