/* fn_8015CE40: AI script command CP_NEARESTUNITMOVEINDIRECT: go to the nearest unit of the list x. With the bit 0x1000 in
 * Unit 0x3B4 only as near as the least range of the unit's weapons: the tiles that are closer are blocked first. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

struct Fn4 {
    void* vt;
    Unit* u;
    u32 x;
    u8 k;
};

static inline void Fn2Set(Fn2* f, void* vt, Unit* u) {
    f->u = u;
    f->vt = vt;
}
static inline void Fn4Set(Fn4* f, void* vt, Unit* u, u32 x, u8 k) {
    f->u = u;
    f->vt = vt;
    f->x = x;
    f->k = k;
}

extern "C" {

extern FilterVt lbl_803872B8[1];
extern FilterVt lbl_803872C8[1];
#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CB8B4;
#endif
extern void fn_80116BD0(Map*, int, int, int, int);
extern void fn_80129550(Unit*, int);
extern int fn_8016D11C(Unit*);
extern void fn_8016EFC8(Unit*, int, int, int, u16, int, int, int);

static inline int InvRange(Unit* u, Inv* v) {
    if (v->item != NULL) {
        return (u8)fn_801107A0(v->item, u);
    }
    return 0;
}

#pragma use_lmw_stmw on
void fn_8015CE40(Unit* u) {
    /*P*/
    Inv* v;
    u32 fl;
    u32 fl2;
    int best;
    int i;
    void* s;
/*E*/
    Fn4 g3;
    Fn4 g2;
    Fn4 f2;
    Fn4 f3;
    Fn2 g1;
    Fn2 f1;
    s16 x2;
    s16 y2;
    s16 y;
    s16 x;
    u32 w = u->w3B4;
    if (!(w & 0x1000)) {
        AiCmd* c = lbl_804CB8B8;
        if (!(lbl_804183F0.flags & 2) && !(w & 0x7000000)) {
            Fn2Set(&f1, lbl_80387308, u);
            Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
            Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
            if (lbl_804CB8B8->x == 0) {
                s = &f1;
            } else {
                s = &f3;
                if (lbl_804CB8B8->fl & 1) {
                    s = &f2;
                }
            }
            if (fn_8016E50C(s, u, &x, &y) == 1) {
                fl = c->fl;
                fn_8016F94C(u, x, y, 1, fn_8016D11C(u), !(fl & 4), (fl >> 1) & 1, -1);
            }
        }
        fn_80129550(u, lbl_804CB8B4);
    } else {
        AiCmd* c = lbl_804CB8B8;
        if (!(lbl_804183F0.flags & 2) && !(w & 0x7000000)) {
            Fn2Set(&g1, lbl_80387308, u);
            Fn4Set(&g3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
            Fn4Set(&g2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
            if (lbl_804CB8B8->x == 0) {
                s = &g1;
            } else {
                s = &g3;
                if (lbl_804CB8B8->fl & 1) {
                    s = &g2;
                }
            }
            if (fn_8016E50C(s, u, &x2, &y2) == 1) {
                v = u->inv;
                best = 0x7FFF;
                i = 0;
                do {
                    if (v == NULL || v->item == NULL) {
                        break;
                    }
                    if (fn_8012BA20(u, v->item) != 0) {
                        if (InvRange(u, v) < (s16)best) {
                            best = InvRange(u, v);
                        }
                    }
                    i++;
                    v++;
                } while (i < 7);
                if ((s16)best < 0x7FFF && (s16)best > 1) {
                    fn_80165F94(u, 6, -1);
                    fn_80116BD0(&lbl_803EC898, (s8)x2, (s8)y2, (s8)(best - 1), (s16)-(fn_8012408C(u) + 1));
                    fl2 = c->fl;
                    fn_8016EFC8(u, x2, y2, 1, fn_8016D11C(u), !(fl2 & 4), (fl2 >> 1) & 1, -1);
                }
            }
        }
        fn_80129550(u, lbl_804CB8B4);
    }
}

}
