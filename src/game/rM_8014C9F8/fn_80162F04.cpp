/* fn_80162F04: AI, target filter (vtable lbl_80387218 in fn_80161E04.cpp): the tile passes if it is at most r tiles away
 * from the leader of the unit's group (Unit 0x3C0, see fn_80127CA0), or if there is no leader. The leader counts at the
 * tile of its last action, if that had a target, else where it stands.
 * What makes it match: |v| is an inline ternary instead of __abs, and ox/oy are int (the original sign-extends in both
 * branches). */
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
BOOL fn_80162F04(H* f, Unit* unused, int x, int y) {
    Unit* o = *(Unit**)((u8*)f->u + 0x3C0);
    int ox;
    int oy;
    if (o == NULL) {
        return 1;
    }
    if (*(void**)((u8*)o + 0x3C4) != NULL) {
        ox = ((s8*)o)[0x3CC];
        oy = ((s8*)o)[0x3CD];
    } else {
        ox = o->x;
        oy = o->y;
    }
    int dy = iab(oy - y);
    int dx = iab(ox - x);
    return dx + dy <= f->r;
}

}
