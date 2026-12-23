/* fn_8017450C (0x720): AI: phase fallback move (names guessed). For every unit on an AI-controlled side, set up the
 * AI state and the danger grid (fn_80166720), then score either every free tile in its move range (when the side's
 * order is the one with the highest count in lbl_803CB860, or that side is of kind 2 while any side is "on") or the
 * tile the search fn_8016E50C/fn_8016F94C proposes, with fn_8015804C. The best unit then moves there (fn_80160610
 * action 1). Same frame as fn_80172E70 and fn_80174014; the tile loop is the one of fn_80174CAC.
 *
 * What closed it, starting from r21_fn_8017450C.cpp:
 * - the four count tests are a counted loop in an inline (TopSide) that the compiler unrolls. Written out by hand, the
 *   first test compares with swapped operands and the table pointer is a local that ends up on the stack;
 * - the count table is read through a byte offset from its address. That address is then set up ahead of the loop's
 *   other hoisted values and gets r30. lbl_803CB860[i], a struct member, a method, an accessor or an (int*) cast leave
 *   16 register lines (r25 for the table), a walking pointer 2 lines;
 * - the unit is set through a reference (UnitSet), so it stays a local of this function and gets its register in
 *   declaration order, after `by` (r20). `v = UnitGet(id)`, directly, through wrappers or inside a reference inline,
 *   puts it ahead of the row pointers (r29, 54 register lines);
 * - inner locals in the order uy, ux, rng, x0, x1, yy, xx, y1 put uy, x0 and y1 on the stack, in that order. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
struct Sb { u8 d[0xC]; };
extern "C" {
extern u8 lbl_80387308[];
extern u8 lbl_803872F8[];
extern struct Sb* lbl_804CB814;
extern u8 lbl_803CAB38[];
extern int lbl_803CB860[4];
int fn_8010E2F4(void*);
void* memset(void*, int, u32);
void fn_80163010(AiCfg*, Unit*);
void fn_80045120(AiAct*, Unit*);
void fn_80045548(AiAct*);
void fn_80166720(Unit*);
void fn_8010E41C(u8*, int);
void fn_80165F94(Unit*, int, int);
s8 fn_8012408C(Unit*);
int fn_801658E4(Unit*, s8, s8);
int fn_8015804C(Unit*, int, int);
BOOL fn_8016E50C(Filt*, Unit*, s16*, s16*);
void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
}
static inline BOOL IsNz(int v) {
    return v != 0;
}
static inline BOOL SideOn(int i, int k) {
    BOOL r = 0;
    if (fn_8010E2F4(&lbl_804CB814[i]) > 0 && lbl_803CAB38[k] == 1) {
        r = 1;
    }
    return r;
}
static inline bool Not(bool v) { return !v; }
/* UnitGet into a local of the caller */
static inline void UnitSet(int id, Unit*& v) {
    id = (u8)id;
    if (id) {
        v = &lbl_804CB810[id - 1];
    } else {
        v = 0;
    }
}
/* the side with the highest count */
static inline u8 TopSide(void) {
    int mx = 0x80000000;
    u8 k;
    int i;
    for (i = 0; i < 4; i++) {
        if (mx < *(int*)((u8*)&lbl_803CB860 + i * 4)) {
            k = i;
            mx = *(int*)((u8*)&lbl_803CB860 + i * 4);
        }
    }
    return k;
}
extern "C" u8 fn_8017450C(void) {
    AiAct* act;
    Map* m;
    int best;
    Unit* bu;
    int bx;
    int by;
    Unit* v;
    bool y;
    int id;
    bool x;
    u8 tbl[0xB];
    Filt a1;
    Filt c1;
    s16 ox;
    s16 oy;
    act = &lbl_803CA870;
    m = &lbl_803EC898;
    x = IsNz(SideOn(0, 0x14));
    x = x | SideOn(3, 0x17);
    x = x | SideOn(1, 0x15);
    x = x | SideOn(2, 0x16);
    best = 0x80000000;
    bu = 0;
    fn_8010E41C(tbl, 0);
    y = Not(x);
    for (id = 1; id <= 0xFE; id++) {
        UnitSet(id, v);
        if (v->person) {
            if (tbl[v->team[8]] && !(v->flags10C & 0x9D)) {
                v->m3D0[0] = 0x40;
                v->b3BC = 0;
                fn_80163010(&lbl_804183F0, v);
                lbl_804183F0.done = 0;
                memset(lbl_804183F0.res, 0, 0x14);
                fn_80045120(act, v);
                fn_80166720(v);
                if (!(lbl_804183F0.flags & 2) && !(v->w3B4 & 0x7000000)) {
                    u8 cur = lbl_803CAB38[0x11];
                    bool on;
                    u8 k;
                    BOOL all;
                    on = IsNz(SideOn(0, 0x14));
                    on = on | SideOn(3, 0x17);
                    on = on | SideOn(1, 0x15);
                    on = on | SideOn(2, 0x16);
                    k = TopSide();
                    all = 0;
                    if ((on && lbl_803CAB38[0x14 + k] == 2) || k == cur) {
                        all = 1;
                    }
                    if (all) {
                        int uy;
                        int ux;
                        int rng;
                        int x0;
                        int x1;
                        int yy;
                        int xx;
                        int y1;
                        fn_80165F94(v, 6, -1);
                        uy = v->y;
                        ux = v->x;
                        rng = fn_8012408C(v);
                        x0 = ux - rng;
                        if (x0 < lbl_803EC898.x0) {
                            x0 = lbl_803EC898.x0;
                        }
                        yy = uy - rng;
                        if (yy < lbl_803EC898.y0) {
                            yy = lbl_803EC898.y0;
                        }
                        x1 = ux + rng;
                        if (x1 > lbl_803EC898.x1 - 1) {
                            x1 = lbl_803EC898.x1 - 1;
                        }
                        y1 = uy + rng;
                        if (y1 > lbl_803EC898.y1 - 1) {
                            y1 = lbl_803EC898.y1 - 1;
                        }
                        for (; yy <= y1; yy++) {
                            for (xx = x0; xx <= x1; xx++) {
                                if (rng >= ABS(ux - xx) + ABS(uy - yy)) {
                                    if (((Map*)&lbl_803EC898)->costS[(s8)xx + (s8)yy * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)xx + (s8)yy * 0x40] == 0 && !fn_801658E4(v, (s8)xx, (s8)yy)) {
                                        u8 t = m->ter[0][(s8)xx + (s8)yy * 0x40];
                                        if (t == 0 || t == v->tid) {
                                            int s = fn_8015804C(v, xx, yy);
                                            if (s > best) {
                                                best = s;
                                                bu = v;
                                                bx = xx;
                                                by = yy;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        Filt* s;
                        a1.u = v;
                        c1.u = v;
                        a1.vt = lbl_80387308;
                        c1.vt = lbl_803872F8;
                        s = &c1;
                        if (y) {
                            s = &a1;
                        }
                        if (fn_8016E50C(s, v, &ox, &oy)) {
                            int sc;
                            fn_8016F94C(v, ox, oy, 1, 0xFFFF, 0, 0, -1);
                            ox = act->x;
                            oy = act->y;
                            sc = fn_8015804C(v, ox, oy);
                            if (sc > best) {
                                bx = ox;
                                best = sc;
                                by = oy;
                                bu = v;
                            }
                        }
                    }
                }
                lbl_804183F0.done = 0;
                fn_80045548(act);
            }
        }
    }
    if (bu) {
        bu->m3D0[0] = 0x40;
        bu->b3BC = 0;
        fn_80163010(&lbl_804183F0, bu);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        fn_80045120(act, bu);
        fn_80166720(bu);
        fn_80160610(1, (s8)bx, (s8)by, 0, (s8)bx, (s8)by, -1, 0, 0);
    }
    return lbl_804183F0.done;
}
