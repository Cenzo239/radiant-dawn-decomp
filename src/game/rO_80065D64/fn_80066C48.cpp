/* fn_80066C48: apply the map objects ("traps") to the battle map (proposed name: applyTrapsToMap).
 * Type 6 goes through fn_80116CFC; type 9 sets flag 0x2 on its tile unless a unit stands there. */
#include "game/rO_80065D64/trap.h"

extern "C" {
extern void fn_80116CFC(Map*, s8, s8, s8);

static inline s8 posX(Trap* t) { return t->x; }
static inline s8 posY(Trap* t) { return t->y; }
static inline u8 unitAt(s8 x, s8 y) { return lbl_803EC898.ter[0][x + y * 64]; }
static inline void addFlag(s8 x, s8 y, u8 f) { lbl_803EC898.ter[3][x + y * 64] |= f; }

#pragma use_lmw_stmw on
void fn_80066C48(void) {
    int i;
    for (i = 0; i < lbl_803CB770.n; i++) {
        Trap* t = At(&lbl_803CB770, i);
        switch (t->type) {
        case 6:
            fn_80116CFC(&lbl_803EC898, t->x, t->y, t->ext);
            break;
        case 9:
            if (unitAt(posX(t), posY(t)) == 0) {
                addFlag(posX(t), posY(t), 2);
            }
            break;
        }
    }
}
}
