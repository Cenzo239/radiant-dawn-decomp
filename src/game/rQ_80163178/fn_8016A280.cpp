/* fn_8016A280: AI: the best tile from which `u` can use the item `p` on `t` (names guessed); returns whether there is one.
 * The tile must be passed by `f` and its threat value must be at most fn_8016D11C(u). */
#include "game/rQ_80163178/common.h"

extern "C" {
int fn_801658E4(Unit*, s8, s8);
u16 fn_801676D8(int, int);
u8 fn_80110880(u8*, Unit*);
u8 fn_801107B8(u8*, Unit*);
void fn_801663E0(int, int, u8, u8, int);
int fn_8016D11C(Unit*);
int fn_8015814C(Unit*, int, int, int);
int fn_80158208(Unit*, int, int, int);
}

static inline u8 Tid(Unit* u) { return u->tid; }

#define GM ((Map*)&lbl_803EC898)
extern "C" {
BOOL fn_8016A280(Unit* u, Unit* t, Inv* p, Filter* f, s16* ox, s16* oy) {
    Map* m = &lbl_803EC898;
    int best;
    int s;
    int y;
    int x;
    {
        u8 a = p->item ? fn_80110880(p->item, u) : 0;
        u8 b = p->item ? fn_801107B8(p->item, u) : 0;
        fn_801663E0(t->x, t->y, b, a, 7);
    }
    best = 0x80000000;
    for (y = GM->y0; y <= GM->y1 - 1; y++) {
        for (x = GM->x0; x <= GM->x1 - 1; x++) {
            if (GM->costS[(s8)x + (s8)y * 0x40] >= 0 && GM->b5S[(s8)x + (s8)y * 0x40] == 0 && !fn_801658E4(u, (s8)x, (s8)y) && m->g4[(s8)x + (s8)y * 0x40] != 0 &&
                (m->ter[0][(s8)x + (s8)y * 0x40] == 0 || m->ter[0][(s8)x + (s8)y * 0x40] == Tid(u))) {
                if (f->at((int)t, (s16)x, (s16)y)) {
                    int d = fn_801676D8((s8)x, (s8)y);
                    if (fn_8016D11C(u) >= d) {
                        s = fn_8015814C(u, x, y, 0);
                        s += fn_80158208(u, x, y, 0);
                        s -= (fn_801676D8((s8)x, (s8)y) >> 4);
                        s -= m->cost2S[(s8)x + (s8)y * 0x40];
                        if (best < s) {
                            *ox = x;
                            best = s;
                            *oy = y;
                        }
                    }
                }
            }
        }
    }
    return best != 0x80000000;
}
}
