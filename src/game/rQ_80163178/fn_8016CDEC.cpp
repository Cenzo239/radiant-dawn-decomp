/* fn_8016CDEC: exact (round 23a); the stores of the new minimum are written m, t, slot.
 * AI: steals with the skill SID_STEAL (names guessed): of the units that the filter accepts beside the tiles in range, the
 * one that carries the best thing of the list "TBL_STEALITEMS", then the action 0x11 on it from the best tile beside it. */
#include "game/rQ_80163178/common.h"
#include "game/rQ_80163178/u_8016CB18.h"

extern "C" {

extern ListHdr lbl_803E7320[];
extern VisitorVt lbl_80387790[1]; /* fn_8016CB18.cpp */
extern u8 lbl_80387338[];         /* vtable of the filter that accepts everything, rM_8014C9F8/fn_80161E04.cpp */
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
FE10_PROTO int fn_8011B77C(void*, p32arg);
#else
extern u32 lbl_804CA5C0;     /* SID_STEAL */
int fn_8011B77C(void*, u32); /* has the unit the skill? */
#endif
int fn_8011EFC8(Unit*, Unit*);
void fn_800CFB34(ListHdr*);       /* clear the list */
void fn_800398E0(void*, int);     /* visit the tiles in range */
void* fn_800CFD18(ListHdr*, int); /* entry of the list */
Unit* fn_800CFB0C(void* e);       /* its unit */
s8 fn_8016CC18(Unit*, Unit*, int*);
int fn_8016D11C(Unit*);
void fn_80169B20(Unit*, u16, int, int, void*, s16*, s16*);
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);

u8 fn_8016CDEC(Unit* u, Filter* f) {
    int r;
    s8 slot;
    int m = 0x7FFFFFFF;
    Unit* t;
    int n;
    if (!fn_8011B77C(u->skills, lbl_804CA5C0)) {
        return 0;
    }
    {
        BesideVisitor g(lbl_80387790, u, f);
        fn_800CFB34(lbl_803E7320);
        fn_800398E0(&g, 0);
    }
    for (n = 0; n < lbl_803E7320->n; n++) {
        Unit* v;
        v = fn_800CFB0C(fn_800CFD18(lbl_803E7320, n));
        if (fn_8011EFC8(u, v)) {
            s8 s = fn_8016CC18(u, v, &r);
            if (s >= 0 && m > r) {
                m = r;
                t = v;
                slot = s;
            }
        }
    }
    if (m != 0x7FFFFFFF) {
        int tx = t->x;
        int ty = t->y;
        Filt g;
        s16 x, y;
        g.vt = lbl_80387338;
        g.u = u;
        fn_80169B20(u, fn_8016D11C(u), tx, ty, &g, &x, &y);
        *(u16*)((u8*)u + 0x3B8) += 1;
        fn_80160610(0x11, (s8)x, (s8)y, t, tx, ty, slot, 0, 0);
    }
    return lbl_804183F0.done;
}

}
