/* fn_8015897C: AI, score for the units standing around the attacker (names guessed): the weights of the tiles near
 * the attacker's position that hold a unit not hostile to it, scaled by byte 7 of the AI profile.
 * What makes it match: the map is read directly instead of through a local pointer (order of the two addi in the
 * prologue), and the out-of-map test is the value of the || expression, not a variable set to 0 and then to 1. */
#include "game/rM_8014C9F8/u_80152274.h"

/* Working copy of a unit for the battle forecast. */
struct BattleUnit {
    Unit unit;   /* 0x000 */
    Unit* orig;  /* 0x3F0, the unit on the map */
};

extern "C" {
extern BattleUnit lbl_803C8E80; /* the attacker */
extern const NearTile lbl_8036A0DC[25];
#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern const NearTile lbl_8036A0DC[25] = NEAR_TILES;
#endif
extern int fn_8010E398(void*, void*); /* 0 same team, 1 hostile, 2 neutral */

static inline BOOL Hostile(Unit* a, Unit* b) {
    return (u8)fn_8010E398(a->team, b->team) == 1;
}

static inline BOOL OutOfMap(s16 x, s16 y) {
    return x < lbl_803EC898.x0 || lbl_803EC898.x1 - 1 < x || y < lbl_803EC898.y0 || lbl_803EC898.y1 - 1 < y;
}

int fn_8015897C(s8* w, AiBest* c) {
    BattleUnit* a = &lbl_803C8E80;
    int r = 0;
    const NearTile* p;
    for (p = lbl_8036A0DC; p->dx != 0x7F; p++) {
        s16 x = p->dx + a->unit.x;
        s16 y = p->dy + a->unit.y;
        if (!OutOfMap(x, y) && lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40] != 0) {
            if (!Hostile(a->orig, UnitGet(lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]))) {
                r += p->weight;
            }
        }
    }
    return 0.03125f * ((f32)r * (f32)w[7]);
}
}
