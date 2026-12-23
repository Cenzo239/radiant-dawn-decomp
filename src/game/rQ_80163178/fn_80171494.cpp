/* fn_80171494 (0x468): AI: nearest reachable tile (by the cost2 grid) that passes the lbl_803877D0 tile test, preferring
 * tiles that are also in move range; the tile goes to *ox / *oy (names guessed). `fl`: 1 skips occupied tiles, 2 skips
 * tiles held by a unit of the same side, 4 skips tiles next to a unit that passes the lbl_80387308 filter, 8 and 0x10
 * clear bits of the kind mask `k`, 0x100 picks the other range setup. Sibling of fn_8016D27C / fn_80171A30.
 * Shape: as in fn_80171A30, `m` is set first and the loops read the map partly through it and partly through a cast of
 * the global. The cast gets the hoisted register; `m` is the value that finds no saved register, and being a constant
 * address it is rebuilt with lis/addi at each use instead of living on the stack. */
#include "game/rQ_80163178/common.h"
/* tile test functor of lbl_803877D0 */
struct KindTest {
    void* vt;
    Unit* u;
    u8 k;
    KindTest(void* v, Unit* w, u8 kk) {
        u = w;
        vt = v;
        k = kk;
    }
};
extern "C" {
extern ListHdr lbl_803E7320[];
extern s16 lbl_8036B278[]; /* x, y offsets of the neighbour tiles, 0x7FFF ends the list */
extern u8 lbl_80387308[];  /* vtable of the unit filter */
extern u8 lbl_803877D0[];  /* vtable of KindTest */
void fn_80165F94(Unit*, int, int);
void fn_80165E18(Unit*, int, int);
void fn_80166110(Unit*, int, int);
int fn_801658E4(Unit*, s8, s8);
void fn_800CFB34(ListHdr*);
void fn_80039708(void*, int, int);
}
static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)fn_8010E398(a->team, b->team) == w;
}
static inline s16 C2A(int x, int y) { return ((Map*)&lbl_803EC898)->cost2S[(s8)x + (s8)y * 0x40]; }
static inline s8 B5(int x, int y) { return ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40]; }
static inline s16 C2(Map* m, int x, int y) { return m->cost2S[(s8)x + (s8)y * 0x40]; }
static inline s16 C1(Map* m, int x, int y) { return m->costS[(s8)x + (s8)y * 0x40]; }
static inline u8 T0(Map* m, int x, int y) { return m->ter[0][(s8)x + (s8)y * 0x40]; }
/* number of units around the tile that pass the filter */
static inline int Cnt(Unit* u, s16 y, s16 x, Filt& g) {
    int n = 0;
    s16* d;
    g.u = u;
    g.vt = lbl_80387308;
    for (d = lbl_8036B278; *d != 0x7FFF; d += 2) {
        int py = y + d[1];
        int px = x + d[0];
        BOOL o = 0;
        if (px < ((Map*)&lbl_803EC898)->x0 || ((Map*)&lbl_803EC898)->x1 - 1 < px || py < ((Map*)&lbl_803EC898)->y0 || ((Map*)&lbl_803EC898)->y1 - 1 < py) {
            o = 1;
        }
        if (!o && T0((Map*)&lbl_803EC898, px, py) && ((Filter*)&g)->check(UnitGet(T0((Map*)&lbl_803EC898, px, py)))) {
            n++;
        }
    }
    return n;
}
extern "C" BOOL fn_80171494(Unit* u, u8 k, u32 fl, s16* ox, s16* oy) {
    Map* m;
    s16 best;
    s16 bc;
    int bx;
    int by;
    int y;
    int x;
    Filt g;
    m = &lbl_803EC898;
    best = 0x7FFF;
    bc = -1;
    fn_80165F94(u, 6, lbl_803EC898.w * m->h);
    if (fl & 0x100) {
        fn_80166110(u, 7, lbl_803EC898.w * m->h);
    } else {
        fn_80165E18(u, 7, lbl_803EC898.w * m->h);
    }
    if (fl & 8) {
        k &= ~1;
    }
    if (fl & 0x10) {
        k &= ~2;
    }
    for (y = ((Map*)&lbl_803EC898)->y0; y <= ((Map*)&lbl_803EC898)->y1 - 1; y++) {
        for (x = ((Map*)&lbl_803EC898)->x0; x <= ((Map*)&lbl_803EC898)->x1 - 1; x++) {
            if (C2A(x, y) >= 0 && B5(x, y) == 0 && !fn_801658E4(u, (s8)x, (s8)y) && (!(fl & 1) || T0(m, x, y) == 0)) {
                if ((fl & 2) && T0(m, x, y)) {
                    Unit* v = UnitGet(T0(m, x, y));
                    if (SameT(u, v, 1)) continue;
                }
                if ((fl & 4) && Cnt(u, y, x, g)) continue;
                {
                    KindTest a(lbl_803877D0, u, k);
                    fn_800CFB34(lbl_803E7320);
                    fn_80039708(&a, (s8)x, (s8)y);
                }
                if (lbl_803E7320->n) {
                    s16 c = C1(m, x, y);
                    s16 c2 = C2(m, x, y);
                    if (T0(m, x, y)) {
                        c = -1;
                    }
                    if (c2 < best) {
                        if (c >= 0 || bc < 0) {
                            best = c2;
                            bc = c;
                            bx = x;
                            by = y;
                        }
                    } else if (c >= 0 && bc < 0) {
                        best = c2;
                        bc = c;
                        bx = x;
                        by = y;
                    }
                }
            }
        }
    }
    if (best != 0x7FFF) {
        KindTest a2(lbl_803877D0, u, k);
        fn_800CFB34(lbl_803E7320);
        fn_80039708(&a2, (s8)bx, (s8)by);
        *ox = bx;
        *oy = by;
        return 1;
    }
    fn_800CFB34(lbl_803E7320);
    return 0;
}
