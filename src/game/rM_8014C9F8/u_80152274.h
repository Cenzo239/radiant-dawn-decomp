/* AI: the choice of a target, of a tile and of a weapon (unit 80152274-80158C8C): what the per-function files of this original
 * file share: the visitors that look for targets, the battles that rate them and the weights of the tiles around a unit.
 * Names are guesses. */
#ifndef U_80152274_H
#define U_80152274_H

#include "game/rM_8014C9F8/ai.h"

/* The vtable of a visitor class, written as data: no RTTI (two zero words), then the function for a unit and the one for a
 * tile. The map functions fn_800392FC, fn_80039800 and fn_800398E0 call a visitor for units or for tiles, and it adds what it
 * accepts to the list lbl_803E7320. The code that makes a visitor stores the address of its table. */
typedef void (*VisitUnit)(void* self, Unit* v);
typedef void (*VisitTile)(void* self, s8 x, s8 y);
struct VisitorVt {
    void* rtti;
    int offset;
    VisitUnit visitUnit;
    VisitTile visitTile;
};

/* One side of a battle to set up (the struct of rB_8002E1C4/battle.h). */
struct Spec {
    Unit* u;
    s8 x, y;    /* 0x4: its tile */
    s8 idx;     /* 0x6: number of its weapon in the inventory */
    u8 f7;      /* 0x7: 1: that weapon also if it does not reach the other unit */
    void* item; /* 0x8: a weapon from elsewhere, or NULL */
    u8 fc;      /* 0xC: 1: with the bonus of the terrain */
};

/* A tile, seen from the tile of a unit, and how much a unit there counts. dx 0x7F ends a table. */
struct NearTile {
    s8 dx;
    s8 dy;
    s8 weight;
};

/* The tiles up to three steps away; fn_80158208 and fn_8015897C have a table of them each. The entry for the tile (-1, -2)
 * reads {-3, 1, 0} in both, as if a comma were missing behind -1: a unit there does not count. */
#define NEAR_TILES                                                            \
    {                                                                         \
        {0, -3, 1},                                                           \
        {-1 -2, 1}, {0, -2, 2}, {1, -2, 1},                                   \
        {-2, -1, 1}, {-1, -1, 2}, {0, -1, 3}, {1, -1, 2}, {2, -1, 1},         \
        {-3, 0, 1}, {-2, 0, 2}, {-1, 0, 3}, {1, 0, 3}, {2, 0, 2}, {3, 0, 1},  \
        {-2, 1, 1}, {-1, 1, 2}, {0, 1, 3}, {1, 1, 2}, {2, 1, 1},              \
        {-1, 2, 1}, {0, 2, 2}, {1, 2, 1},                                     \
        {0, 3, 1},                                                            \
        {0x7F}                                                                \
    }

extern "C" {

extern VisitorVt lbl_80386EA0[1];
extern VisitorVt lbl_80386EB0[1];
extern VisitorVt lbl_80386EC0[1];
extern VisitorVt lbl_80386ED0[1];

/* What the two sides of the battles that rate an attack start from, attacker and target. It looks as if the original passed
 * literals, fn_800269E4(battle, (Spec){u, x, y, idx, 0, NULL, 1}, (Spec){...}), and these are their constant parts; but MWCC
 * makes the constant part of a literal read-only, and these are not. */
extern Spec lbl_80386EE0, lbl_80386EF0; /* the attack from each of the tiles in reach */
extern Spec lbl_80386F00, lbl_80386F10; /* the attack from the best of them */
extern Spec lbl_80386F20, lbl_80386F30; /* a shot with a weapon that stands on the map (fn_80157548) */
extern Spec lbl_80386F40, lbl_80386F50; /* the attack with an item that the unit does not carry (fn_8015797C) */

extern void fn_800269E4(u8* battle, const Spec& attacker, const Spec& target);
extern u8 fn_80127520(Unit*);  /* number of the weapon that the unit fights with */
extern void* fn_80066D18(u8*); /* weapon of a map object */

}

#endif
