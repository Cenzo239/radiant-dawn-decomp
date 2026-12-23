/* fn_80166720 (0xFB8): AI: build the danger grid (g3) for `u` (names guessed). For every hostile unit on the map that
 * can act against `u`, the damage its best melee weapon (range 1, most power) and its best ranged weapon (longest
 * range, then most power) would do to `u` is forecast and spread over the free tiles within u's move that the weapon
 * can hit, keeping the larger value per tile (at most 255) in a work buffer, which is then added into g3 (again at most
 * 255) and cleared for the next unit. A last pass adds the damage of the traps (map objects of type 0xE) that go off
 * next turn.
 * Sibling of fn_80167704, same grid walk with weapon power instead of forecast damage.
 * Shape: both weapons go through the same block, a macro as in fn_80167704, whose locals are coloured as the function's
 * own ones in declaration order. The block works on its own copy of the damage: a u16 that is a copy of another variable
 * is extended again before the clamp. The forecast is an inline (both uses share one pair of templates in .rodata, the
 * attacker's first) that returns int: with u16 the two damage values would be extended again in the test after it.
 * The free-tile test has to be a macro. The last pass reads the bounds through the global, except for the first row,
 * and has the trap's damage in a variable of its own. */
#include "game/rQ_80163178/common.h"
#pragma use_lmw_stmw off /* _savegpr_14 here, unlike the rest of the region */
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
/* map object, layout from rO_80065D64/trap.h */
struct Trap {
    s8 x;    /* 0x0 */
    s8 y;    /* 0x1 */
    u8 type; /* 0x2 */
    s8 ext;  /* 0x3 */
    u8 d[4]; /* 0x4: type 0xE: period in turns, then two factors, product / 100 is the damage */
};
extern "C" {
extern char lbl_8036B100[]; /* allocation name */
extern u8 lbl_803C8E80[];   /* battle context, one side every 0x4A0 bytes */
extern u8 lbl_803CB770[];   /* trap list */
extern u8 lbl_803CAB38[];   /* 0x12: current turn */
void fn_80114B44(Map*, int, int);
void* fn_80078CCC(int, const char*, int);
void fn_80078E24(void*);
int fn_801148D8(Map*, int);
void fn_801148CC(Map*, u16*);
void DCZeroRange(void*, u32);
s8 fn_8012408C(Unit*);
void fn_80165F94(Unit*, int, int);
int fn_8011F1A8(Unit*, Unit*);
int fn_8012BA20(Unit*, u8*);
u8 fn_801107C0(u8*, Unit*);
u8 fn_80110DA8(Inv*);
u32 fn_80170664(Unit*, Unit*, Inv*);
s8 fn_80127520(Unit*);
void fn_800269E4(void*, const Spec&, const Spec&);
u16* fn_80165818(void);
void fn_8002742C(void*, int);
int fn_801586C8(void*, void*, int*, int*, int);
void fn_80170910(Unit*, Inv*);
u8* fn_80158C98(void);
int fn_800A05B0(int, int, int);
void fn_80026CD8(void*, Unit*, int);
void fn_8002C170(void*);
Trap* fn_80066130(u8*, int, int, int);
int fn_80067128(Trap*, int);
}
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
/* fn_8010E398: 0 same army, 1 hostile, 2 neither */
static inline BOOL SameTeam(u8* a, u8* b, int w) { return (u8)fn_8010E398(a, b) == w; }
/* longest range of the weapon in `v`'s hands, 0 for an empty slot */
static inline u8 Range(Inv* p, Unit* v) { return p->item ? fn_801107C0(p->item, v) : 0; }
/* fn_801658E4 inlined: is the tile closed to `u`? */
static inline int Blocked(Unit* u, s8 x, s8 y) {
    u8* s;
    int r;
    if (!u || u->team[8] != 2) {
        return 0;
    }
    s = fn_80158C98();
    if (s && (*(u32*)(s + 0x14) & 0x800)) {
        return 0;
    }
    if (lbl_803EC898.ter[4][x + y * 0x40] != 0) {
        r = 0;
        if (fn_800A05B0(0xD, x, y) || fn_800A05B0(0x2A, x, y) || fn_800A05B0(0xE, x, y) || fn_800A05B0(9, x, y)) {
            r = 1;
        }
        return r;
    }
    return 0;
}
/* forecast damage of `v` attacking `u` with the weapon in `slot` */
static inline int AttackDamage(Unit* v, Unit* u, int slot) {
    int atkDmg;
    int defDmg;
    fn_800269E4(lbl_803C8E80, (Spec){v, v->x, v->y, slot, 1, NULL, 0}, (Spec){u, u->x, u->y, fn_80127520(u), 1, NULL, 0});
    fn_801148CC(&lbl_803EC898, fn_80165818());
    fn_8002742C(lbl_803C8E80, 0xF);
    fn_801586C8(lbl_803C8E80, lbl_803C8E80 + 0x4A0, &atkDmg, &defDmg, 0);
    return atkDmg;
}
/* tile (x, y) is on the current path grid, free and not closed to `u` */
#define FREE_TILE(x, y) \
    (lbl_803EC898.curS[(s8)(x) + (s8)(y) * 0x40] >= 0 && lbl_803EC898.b5S[(s8)(x) + (s8)(y) * 0x40] == 0 && !Blocked(u, x, y))
/* set x0, x1, yy and y1 to the part of the map within `mv` tiles of (ux, uy) */
#define MOVE_AREA() \
    x0 = ux - mv; \
    if (x0 < m->x0) { \
        x0 = m->x0; \
    } \
    yy = uy - mv; \
    if (yy < m->y0) { \
        yy = m->y0; \
    } \
    x1 = ux + mv; \
    if (x1 > m->x1 - 1) { \
        x1 = m->x1 - 1; \
    } \
    y1 = uy + mv; \
    if (y1 > m->y1 - 1) { \
        y1 = m->y1 - 1; \
    }
/* spread the damage `D` of `v`'s weapon in slot `I` over buf */
#define SPREAD(I, D) \
    { \
        u16 dmg = D; \
        int x0; \
        int x1; \
        int y1; \
        int yy; \
        int xx; \
        fn_80170910(v, &v->inv[I]); \
        fn_801148CC(m, save); \
        MOVE_AREA() \
        for (; yy <= y1; yy++) { \
            for (xx = x0; xx <= x1; xx++) { \
                if (mv >= ABS(ux - xx) + ABS(uy - yy) && FREE_TILE(xx, yy)) { \
                    if (m->g4[(s8)xx + (s8)yy * 0x40] != 0 && m->g3[(s8)xx + (s8)yy * 0x40] < 0xFF) { \
                        int idx = xx + yy * lbl_803EC898.w; \
                        if (dmg > 0xFF) { \
                            dmg = 0xFF; \
                        } \
                        buf[idx] = Max(buf[idx], (u8)dmg); \
                        dirty = 1; \
                    } \
                } \
            } \
        } \
    }

extern "C" void fn_80166720(Unit* u) {
    Map* m = &lbl_803EC898;
    int size;
    u8* buf;
    u16* save; /* u's own path grid */
    int uy;
    int ux;
    int mv;
    u8 dirty;
    int y;
    int x;
    Unit* v;
    int meleeIdx;
    int rangedIdx;
    Inv* melee;
    Inv* ranged;
    int i;
    u16 meleeDmg;
    u16 rangedDmg;
    fn_80114B44(m, 8, 0);
    size = ((s16)(lbl_803EC898.w * m->h) + 0x1F) & ~0x1F;
    buf = (u8*)fn_80078CCC(size, lbl_8036B100, 0);
    save = (u16*)fn_80078CCC(fn_801148D8(m, 6), lbl_8036B100, 0);
    DCZeroRange(buf, size);
    uy = u->y;
    ux = u->x;
    mv = fn_8012408C(u);
    dirty = 0;
    fn_801148CC(m, save);
    fn_80165F94(u, 0xC, -1);
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            u8 id = m->ter[0][(s8)x + (s8)y * 0x40];
            if (id == 0) {
                continue;
            }
            v = UnitGet(id);
            if (!SameTeam(u->team, v->team, 1) || (v->flags10C & 0x9D) || !fn_8011F1A8(v, u)) {
                continue;
            }
            rangedIdx = -1;
            meleeIdx = -1;
            melee = 0;
            ranged = 0;
            for (i = 0; i < 7; i++) {
                Inv* p = &v->inv[i];
                if (!p || !p->item) {
                    break;
                }
                if (fn_8012BA20(v, p->item)) {
                    if (Range(p, v) > 1) {
                        if (!ranged || Range(p, v) > Range(ranged, v)
                            || (Range(p, v) == Range(ranged, v) && fn_80110DA8(p) > fn_80110DA8(ranged))) {
                            rangedIdx = i;
                            ranged = p;
                        }
                    } else {
                        if (!melee || fn_80110DA8(p) > fn_80110DA8(melee)) {
                            melee = p;
                            meleeIdx = i;
                        }
                    }
                }
            }
            if (!melee && !ranged) {
                continue;
            }
            meleeDmg = 0;
            rangedDmg = 0;
            if (melee && fn_80170664(v, u, melee) == 1) {
                meleeDmg = AttackDamage(v, u, meleeIdx);
                if (meleeDmg == 0) {
                    meleeIdx = -1;
                }
            }
            if (ranged && fn_80170664(v, u, ranged) == 1) {
                rangedDmg = AttackDamage(v, u, rangedIdx);
                if (rangedDmg == 0) {
                    rangedIdx = -1;
                }
            }
            if (meleeDmg == 0 && rangedDmg == 0) {
                continue;
            }
            fn_80165F94(v, 6, -1);
            if (meleeIdx >= 0) SPREAD(meleeIdx, meleeDmg)
            if (rangedIdx >= 0) SPREAD(rangedIdx, rangedDmg)
            if (dirty) {
                int x0;
                int x1;
                int y1;
                int yy;
                int xx;
                fn_801148CC(m, save);
                MOVE_AREA()
                for (; yy <= y1; yy++) {
                    for (xx = x0; xx <= x1; xx++) {
                        if (mv >= ABS(ux - xx) + ABS(uy - yy) && FREE_TILE(xx, yy)) {
                            u8* q = &buf[xx + yy * lbl_803EC898.w];
                            if (*q) {
                                u32 t = *q + m->g3[(s8)xx + (s8)yy * 0x40];
                                if (t > 0xFF) {
                                    t = 0xFF;
                                }
                                m->g3[(s8)xx + (s8)yy * 0x40] = t;
                                *q = 0;
                            }
                        }
                    }
                }
                dirty = 0;
            }
        }
    }
    fn_80026CD8(lbl_803C8E80, u, -1);
    fn_8002C170(lbl_803C8E80);
    fn_801148CC(m, save);
    for (y = m->y0; y <= lbl_803EC898.y1 - 1; y++) {
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (FREE_TILE(x, y)) {
                Trap* t = fn_80066130(lbl_803CB770, (s8)x, (s8)y, 0xE);
                if (t && fn_80067128(t, *(s16*)(lbl_803CAB38 + 0x12) + 1)) {
                    int dmg = (f32)(t->d[2] * t->d[1]) / 100.0f;
                    int sum = dmg + m->g3[(s8)x + (s8)y * 0x40];
                    if (sum > 0xFFFF) {
                        sum = 0xFFFF;
                    }
                    if (sum < 0) {
                        sum = 0;
                    }
                    m->g3[(s8)x + (s8)y * 0x40] = sum;
                }
            }
        }
    }
    fn_80078E24(save);
    fn_80078E24(buf);
}
