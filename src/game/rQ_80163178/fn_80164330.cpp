/* fn_80164330 (0x2A8): AI: move toward the tile of a unit on the other side that carries a healing staff (item kind 0xE,
 * sub-kind 0x81; names guessed). The free tile with the lowest fn_80171378 value and then the lowest path cost wins and
 * is handed to fn_8016F94C with `item`. Sibling of fn_80164064, same grid walk with another target test.
 * Shape: the item loop is an inline returning the s8 slot; it indexes v->inv, so its pointer is the compiler's own
 * strength-reduced temporary, and it declares the result before the counter. `v` comes from a wrapper of UnitGet, which
 * puts it one inline level below that loop's locals. */
#include "game/rQ_80163178/common.h"
extern "C" {
extern u8 lbl_80387308[]; /* vtable of the tile filter */
void fn_80165F94(Unit*, int, int);
int fn_801658E4(Unit*, s8, s8);
int fn_80171378(int, int, Filt*);
void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);
u8* fn_801116B8(Inv*);
}
static inline BOOL SameTeam(Unit* a, Unit* b, int w) {
    return (u8)fn_8010E398(a->team, b->team) == w;
}
static inline Unit* UnitAt(int id) { return UnitGet(id); }
static inline u8 UnitId(Unit* u) { return u->tid; }
static inline u8 ItemKind(Inv* p) { return p->item ? p->item[0x12] : 0x13; }
static inline u8 ItemSubKind(Inv* p) { return p->item ? p->item[0x14] : 0x13; }
/* slot of the first healing staff, -1 when there is none */
static inline s8 FindStaff(Unit* v) {
    int r = -1;
    int i;
    for (i = 0; i < 7; i++) {
        Inv* q = &v->inv[i];
        if (!q || !q->item) {
            break;
        }
        if (!(*(u32*)(fn_801116B8(q) + 4) & 0x20) && ItemKind(q) == 0xE && ItemSubKind(q) == 0x81) {
            r = i;
            break;
        }
    }
    return r;
}
extern "C" u8 fn_80164330(Unit* u, u16 item) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    } else {
        Map* m = &lbl_803EC898;
        int cb = 0x7FFFFFFF;
        int best = 0xFF;
        int bx;
        int by;
        int y;
        int x;
        Unit* v;
        Filt g;
        fn_80165F94(u, 6, lbl_803EC898.w * m->h);
        for (y = m->y0; y <= m->y1 - 1; y++) {
            for (x = m->x0; x <= m->x1 - 1; x++) {
                if (m->costS[(s8)x + (s8)y * 0x40] >= 0 && m->b5S[(s8)x + (s8)y * 0x40] == 0 && !fn_801658E4(0, (s8)x, (s8)y) && m->ter[0][(s8)x + (s8)y * 0x40]) {
                    v = UnitAt(m->ter[0][(s8)x + (s8)y * 0x40]);
                    if (u != v && !SameTeam(u, v, 1) && FindStaff(v) >= 0) {
                        int c;
                        g.u = u;
                        g.vt = lbl_80387308;
                        c = fn_80171378((s16)x, (s16)y, &g);
                        if (c <= cb && m->curS[(s8)x + (s8)y * 0x40] < best) {
                            cb = c;
                            best = (u8)m->curS[(s8)x + (s8)y * 0x40];
                            bx = (s16)x;
                            by = (s16)y;
                        }
                    }
                }
            }
        }
        if (cb != 0x7FFFFFFF && m->ter[0][(s8)bx + (s8)by * 0x40] != UnitId(u)) {
            fn_8016F94C(u, bx, by, 1, item, 0, 0, -1);
        }
        return lbl_804183F0.done;
    }
}
