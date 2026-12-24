/* fn_801729C0: exact (round m35). Levers: vx/vy are s8 like the fields they copy (u8 casts at the subtraction), dx/dy
 * declared after ty/tx/i, and `(s8)(u8)f->y` at the list call.
 * AI: lbl_803877C0::visitUnit (fn_8016D070.cpp; names guessed): can the unit shove `v` from the tile (f->x, f->y)? The tile
 * behind `v` has to be free, within reach of `v`, and without a map object of the kind 0xC. */
#include "game/rQ_80163178/common.h"
#include "game/rQ_80163178/u_8016CB18.h"

extern "C" {

extern ListHdr lbl_803E7320[];
extern u8 lbl_803CB770[]; /* the map objects */
int fn_8011EE3C(Unit*, Unit*);
void fn_801151BC(Map*, Unit*);
s16 fn_80115CD8(Map*, int, int);           /* cost of a tile */
int fn_80116DB8(Map*, int, int, int, int); /* can one step from a tile to the other? */
void* fn_80066130(u8*, int, int, int);     /* map object of a kind on a tile */
#if TARGET_PC
FE10_PROTO void fn_800CFC50(ListHdr*, int, int, u8, p32arg);
#else
void fn_800CFC50(ListHdr*, int, int, u8, int); /* add an entry to the list: tile, unit, object */
#endif

void fn_801729C0(BesideVisitor* f, Unit* v) {
    if (f->f->check(v) && fn_8011EE3C(f->u, v)) {
        s8 vx = v->x;
        s8 vy = v->y;
        int ty;
        int tx;
        int i;
        s8 dx = (u8)vx - (u8)f->x;
        s8 dy = (u8)vy - (u8)f->y;
        fn_801151BC(&lbl_803EC898, v);
        ty = (s8)vy + dy;
        tx = (s8)vx + dx;
        i = (s8)tx + (s8)ty * 0x40;
        if (lbl_803EC898.ter[0][i] == 0 && !(lbl_803EC898.ter[3][i] & 1) && (s16)fn_80115CD8(&lbl_803EC898, (s8)tx, (s8)ty) <= 0x7530) {
            if (fn_80116DB8(&lbl_803EC898, (s8)vx, (s8)vy, (s8)tx, (s8)ty) && lbl_803EC898.b5S[i] == 0 && !fn_80066130(lbl_803CB770, (s8)tx, (s8)ty, 0xC)) {
                fn_800CFC50(lbl_803E7320, f->x, (s8)(u8)f->y, v->tid, 0);
            }
        }
    }
}
}
