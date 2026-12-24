/* fn_80164064: AI: move to the best tile that is a shelter or has an ally with a healing staff on it (bit 2 of w3B4), as
 * long as its threat value (fn_801676D8) is at most `lim`. The tile with the lowest fn_80171378 value and then the lowest
 * path cost wins. Sibling of fn_80163C8C and fn_80164330 (names guessed).
 * Shape: the final test reads the unit id through an accessor. */
#include "game/rQ_80163178/common.h"

struct Terrain {
    u8 pad0[8];
    u8* attr; /* 0x8: byte 6 != 0 for a shelter tile */
};

extern "C" {
extern u8 lbl_80387308[]; /* vtable of the tile filter */
void fn_80165F94(Unit*, int, int);
int fn_801658E4(Unit*, s8, s8);
u16 fn_801676D8(int, int);
Terrain* fn_801181E8(Map*, int, int);
int fn_80171378(int, int, Filt*);
void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);
}

static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)fn_8010E398(a->team, b->team) == w;
}
static inline u8 UnitId(Unit* u) { return u->tid; }

extern "C" {
u8 fn_80164064(Unit* u, u32 lim) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    } else {
        Map* m = &lbl_803EC898;
        int cb = 0x7FFFFFFF;
        int best = 0xFF;
        int bx;
        int by;
        int y;
        int x;
        Unit* v;
        Filt g;
        fn_80165F94(u, 6, lbl_803EC898.w * m->h);
        for (y = m->y0; y <= m->y1 - 1; y++) {
            for (x = m->x0; x <= m->x1 - 1; x++) {
                if (m->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !fn_801658E4(u, (s8)x, (s8)y) && lim >= fn_801676D8((s8)x, (s8)y)) {
                    if (fn_801181E8(m, (s8)x, (s8)y)->attr[6]) {
                        if (m->ter[0][(s8)x + (s8)y * 0x40]) {
                            v = UnitGet(m->ter[0][(s8)x + (s8)y * 0x40]);
                            if (SameT(u, v, 1)) continue;
                            if (!(v->w3B4 & 0x7000000) || (v->w3B4 & 4)) {} else continue;
                        }
                    } else {
                        if (m->ter[0][(s8)x + (s8)y * 0x40] == 0) continue;
                        v = UnitGet(m->ter[0][(s8)x + (s8)y * 0x40]);
                        if (SameT(u, v, 1)) continue;
                        if (!(v->w3B4 & 4)) continue;
                    }
                    {
                        int c;
                        g.u = u;
                        g.vt = lbl_80387308;
                        c = fn_80171378((s16)x, (s16)y, &g);
                        if (c <= cb && m->curS[(s8)x + (s8)y * 0x40] < best) {
                            cb = c;
                            best = (u8)m->curS[(s8)x + (s8)y * 0x40];
                            bx = (s16)x;
                            by = (s16)y;
                        }
                    }
                }
            }
        }
        if (cb != 0x7FFFFFFF && m->ter[0][(s8)bx + (s8)by * 0x40] != UnitId(u)) {
            int K = 0x10000;
            fn_8016F94C(u, bx, by, 1, (u16)(K - 1), 0, 0, -1);
        }
        return lbl_804183F0.done;
    }
}
}
