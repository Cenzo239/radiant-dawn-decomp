/* fn_80057B7C: exact (round m36), mirror image of fn_800578FC (nearest tile to the left; links it at +0x14). Lever: a cast self-copy right after the second load (`ty = t->y; ty = (s8)(int)ty;`) swaps the two volatile load registers (p->y r4, t->y r5). */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on
typedef struct Tile { s8 x; s8 y; u8 pad2[0x12]; struct Tile* n14; struct Tile* n18; struct Tile* n1c; struct Tile* n20; struct Tile* n24; } Tile;
extern "C" Tile* fn_800CFD18(Word* w, int i);
static inline int iabs(int v) { return v < 0 ? -v : v; }
extern "C" int fn_80057B7C(Tile* t) {
        s16 best;
    Tile* b;
    int i;
    s8 oy;
    Tile* p;
    s8 ty;
    int a2;
    int a;
    s16 d;

    best = 0x7fff;
    b = 0;
    for (i = 0; i < lbl_803E7320.i0; i++) {
        p = fn_800CFD18(&lbl_803E7320, i);
        if (t == p) continue;
        if (t->x <= p->x) continue;
        oy = p->y;
        ty = t->y;
        ty = (s8)(int)ty;
        a2 = ty - oy;
        a = t->x - p->x;

        a2 = iabs(a2); a = iabs(a); d = a + a2;
        if (best < d) continue;
        if (b == 0 || best != d || (b->x == p->x ? oy < b->y : b->x < p->x)) {
            best = d;
            b = p;
        }
    }
    t->n14 = b ? b : t;
    return b != 0;
}
