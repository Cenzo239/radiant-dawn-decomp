/* fn_8016B90C (0x4F4): AI: use the item in `slot` (a sleep/berserk-type staff, names guessed) on the unit in range that
 * is worth it most: fn_80108F68 finds no status on it and it carries an item it can use; the score is the hit rate (at
 * least 5) plus fn_80126BA4. Same routine as fn_8016B3F4 with another target test and score.
 * Shape: the two battle sides are compound literals in the call (last argument first: target, then attacker; the
 * attacker's template comes first in .rodata). The item loop indexes v->inv, so its pointer is the compiler's own
 * strength-reduced temporary. Here `p` and `v` are coloured as plain locals in declaration order, so `v` is set through
 * a reference (as an inline's result it would be coloured before the hoisted map rows). */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
/* one side of a battle */
struct Spec {
    Unit* u;    /* 0x0 */
    s8 x;       /* 0x4 */
    s8 y;       /* 0x5 */
    s8 idx;     /* 0x6: item slot */
    u8 f7;      /* 0x7 */
    void* item; /* 0x8 */
    u8 fC;      /* 0xC */
    u8 padD[3];
};
extern "C" {
extern u8 lbl_803C8E80[]; /* battle context */
void fn_80114B44(Map*, int, int);
void fn_80114888(Map*, int);
void fn_80165F94(Unit*, int, int);
void fn_80169C70(Unit*, void*);
void fn_80170B70(Unit*, Inv*);
u8 fn_80110880(u8*, Unit*);
s8 fn_8012408C(Unit*);
u32 fn_80108F68(void*);
int fn_8012B63C(Unit*, u8*);
int fn_8016A280(Unit*, Unit*, Inv*, void*, s16*, s16*);
s8 fn_80127520(Unit*);
void fn_800269E4(void*, const Spec&, const Spec&);
void fn_8002C0EC(void*, s8);
u8 fn_80120928(Unit*, Unit*);
u8 fn_80126BA4(Unit*);
void fn_8012A088(Unit*, int);
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
}
static inline void UnitAt(int id, Unit*& r) {
    id = (u8)id;
    if (id) {
        r = &lbl_804CB810[id - 1];
    } else {
        r = 0;
    }
}
static inline BOOL HasUsableItem(Unit* v) {
    int i;
    for (i = 0; i < 7; i++) {
        Inv* q = &v->inv[i];
        if (!q || !q->item) {
            break;
        }
        if (fn_8012B63C(v, q->item)) {
            return 1;
        }
    }
    return 0;
}
extern "C" u32 fn_8016B90C(Unit* u, int slot, Filter* f, void* arg) {
    Map* m = &lbl_803EC898;
    Inv* p;
    s16 bx;
    u8 bs;
    s16 by;
    Unit* bv;
    int uy;
    int ux;
    int rng;
    int x0;
    int x1;
    int y1;
    int y;
    int x;
    Unit* v;
    int s;
    s16 ox;
    s16 oy;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        fn_80114B44(m, 6, -1);
        fn_80114888(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        fn_80165F94(u, 6, -1);
    }
    fn_80169C70(u, arg);
    p = &u->inv[slot];
    fn_80170B70(u, p);
    bv = 0;
    bs = 0;
    uy = u->y;
    ux = u->x;
    rng = fn_8012408C(u) + (p->item ? fn_80110880(p->item, u) : 0);
    x0 = ux - rng;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y = uy - rng;
    if (y < lbl_803EC898.y0) {
        y = lbl_803EC898.y0;
    }
    x1 = ux + rng;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + rng;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            if (rng >= ABS(ux - x) + ABS(uy - y)) {
                if (m->g4[(s8)x + (s8)y * 0x40]) {
                    u8 t = m->ter[0][(s8)x + (s8)y * 0x40];
                    if (t && t != u->tid) {
                        UnitAt(t, v);
                        if ((lbl_804183F0.flags & 4) || f->check(v)) {
                            if (fn_80108F68((u8*)v + 0x110) != 1 && HasUsableItem(v)) {
                                if (fn_8016A280(u, v, p, arg, &ox, &oy)) {
                                    fn_800269E4(lbl_803C8E80, (Spec){u, ox, oy, slot, 0, 0, 1}, (Spec){v, v->x, v->y, fn_80127520(v), 1, 0, 1});
                                    fn_8002C0EC(lbl_803C8E80, slot);
                                    s = (s8)fn_80120928(u, v);
                                    if (s >= 5 && bs <= s + fn_80126BA4(v)) {
                                        bs = s + fn_80126BA4(v);
                                        bx = ox;
                                        by = oy;
                                        bv = v;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (bv) {
        if (slot >= 0 && slot < 7) {
            fn_8012A088(u, slot);
            slot = 0;
        }
        fn_80160610(0x10, (s8)bx, (s8)by, bv, (s8)*(u8*)&bv->x, (s8)*(u8*)&bv->y, (s8)slot, 0, 0);
        u->h3BE = bs;
    }
    return bv != 0;
}
