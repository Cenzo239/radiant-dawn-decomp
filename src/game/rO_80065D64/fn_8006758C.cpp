/* fn_8006758C: mark the attack range of a unit's items (proposed name: markUnitItemRanges).
 * The unit's own entry in the map's unit grid is cleared meanwhile and restored at the end. */
#include "game/rO_80065D64/unit.h"
#include "game/rO_80065D64/map.h"

extern "C" {
extern Map lbl_803EC898;
int fn_8012BA20(Unit*, u8*);
u8 fn_801107A0(u8*, Unit*);
u8 fn_801107C0(u8*, Unit*);
void fn_800673A0(s8, s8);

static inline int RangeMin(Inv* it, Unit* u) {
    if (it->item != 0) {
        return fn_801107A0(it->item, u);
    }
    return 0;
}

static inline int RangeMax(Inv* it, Unit* u) {
    if (it->item != 0) {
        return fn_801107C0(it->item, u);
    }
    return 0;
}

static inline s8 posX(Unit* u) { return u->x; }
static inline s8 posY(Unit* u) { return u->y; }
static inline int tile(s8 x, s8 y) { return x + y * 64; }

#pragma use_lmw_stmw on
void fn_8006758C(Unit* u) {
    u8 save;
    Inv* it = u->inv;
    s8 mn = 100;
    s8 mx;
    int i;

    save = lbl_803EC898.ter[0][tile(posX(u), posY(u))];
    lbl_803EC898.ter[0][tile(posX(u), posY(u))] = 0;
    mx = 0;
    for (i = 0; i < 7; i++) {
        if (it == 0 || it->item == 0) {
            break;
        }
        if (fn_8012BA20(u, it->item)) {
            int a = RangeMin(it, u);
            int b = RangeMax(it, u);
            if (mn > a || b > mx) {
                if (a < mn) {
                    mn = a;
                }
                if (mx < b) {
                    mx = b;
                }
                fn_800673A0((s8)a, (s8)b);
            }
        }
        it++;
    }
    lbl_803EC898.ter[0][u->x + (u->y << 6)] = save;
}
}
