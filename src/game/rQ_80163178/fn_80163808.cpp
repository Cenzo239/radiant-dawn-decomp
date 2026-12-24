/* fn_80163808: AI: take the best healing item that a unit of the same army within reach carries, from a tile next to it
 * (action 0x35). Names are guesses. Shape: all locals at the top of the function in this order. */
#include "game/rQ_80163178/u_80163178.h"
#pragma use_lmw_stmw on

/* a tile or unit filter, built in place: the class table is stored by hand */
struct Filt {
    void* vt;
    Unit* u;
    Filt(void* v, Unit* w) {
        u = w;
        vt = v;
    }
};
struct Filt2 { void* vt; Unit* u; };
struct ListHdr { int n; };
static inline u8 ItemB(u8* it, int off) { return it ? it[off] : 0x13; }

extern "C" {
extern ListHdr lbl_803E7320[]; /* list of the units that the last search found */
extern u8 lbl_80387328[];
extern u8 lbl_80387338[];
int fn_80129A8C(Unit*);
void fn_8016CB18(Unit*, Filt*);
void* fn_800CFD18(ListHdr*, int);
Unit* fn_800CFB0C(void* e);
void fn_80169B20(Unit*, int, int, int, Filt*, s16*, s16*);
int fn_8012BC2C(Unit*, void*); /* can the unit use the item? */
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
void fn_80114888(Map*, int);
void fn_80114B44(Map*, int, int);
void fn_80165F94(Unit*, int, int);
Inv* fn_801633C0(Unit* u, Inv* a, Inv* b);

u8 fn_80163808(Unit* u, int a) {
    void* item;
    Inv* p;
    Map* m;
    Unit* tu;
    Inv* best;
    int n;
    Unit* v;
    int i;
    int bi;
    Inv* r;
    m = &lbl_803EC898;
    if (fn_80129A8C(u) < 0) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        fn_80114B44(m, 6, -1);
        fn_80114888(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        fn_80165F94(u, 6, -1);
    }
    {
        Filt f(lbl_80387328, u);
        fn_8016CB18(u, &f);
    }
    tu = 0;
    best = 0;
    for (n = 0; n < lbl_803E7320->n; n++) {
        v = fn_800CFB0C(fn_800CFD18(lbl_803E7320, n));
        p = v->inv;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (fn_8012BC2C(u, p->item)) {
                if (ItemB(p->item, 0x12) == 0xE && ItemB(p->item, 0x14) == 0x81) {
                    if (!best) {
                        tu = v;
                        bi = i;
                        best = p;
                    } else {
                        r = fn_801633C0(u, p, best);
                        if (r != best) {
                            tu = v;
                            bi = i;
                            best = r;
                        }
                    }
                }
            }
        }
    }
    if (tu) {
        Filt2 g;
        s16 x, y;
        int tx = tu->x;
        int ty = tu->y;
        g.vt = lbl_80387338;
        g.u = u;
        fn_80169B20(u, a, tx, ty, (Filt*)&g, &x, &y);
        fn_80160610(0x35, (s8)x, (s8)y, tu, (s8)x, (s8)y, (s8)bi, 0, 0);
        item = best->item;
        u->h3BE = (s8)ItemHeal(u, item);
    }
    return lbl_804183F0.done;
}

}
