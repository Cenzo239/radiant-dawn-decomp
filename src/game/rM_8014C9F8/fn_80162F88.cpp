/* fn_80162F88: AI, target filter (vtable lbl_80387208 in fn_80161E04.cpp): the tile passes if it is more than r tiles away
 * from the unit.
 * What makes it match: the coordinates are read into s8 locals, |v| is an inline ternary, and the comparison is
 * r < dx + dy. */
#include "game/rM_8014C9F8/ai.h"

struct H {
    void* vt;
    Unit* u;   /* 0x4 */
    int r;     /* 0x8 */
    u8 k;      /* 0xC */
};

extern "C" {

static inline int iab(int v) { return v < 0 ? -v : v; }

#pragma use_lmw_stmw off
BOOL fn_80162F88(H* f, Unit* unused, int x, int y) {
    s8 uy = f->u->y;
    s8 ux = f->u->x;
    int dy = iab(uy - y);
    int dx = iab(ux - x);
    return f->r < dx + dy;
}

}
