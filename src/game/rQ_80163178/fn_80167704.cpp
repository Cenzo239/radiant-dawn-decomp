/* fn_80167704 (0x704): AI: build the threat grid (g3) of the army hostile to `team` (names guessed). For every such unit
 * on the map, its strongest melee weapon (range 1) and its strongest ranged weapon are spread over the tiles they can
 * reach this turn, keeping the larger value per tile (at most 255) in a work buffer, which is then added into g3 (again
 * at most 255) and cleared for the next unit.
 * Shape: both weapons go through the same block, whose locals are coloured as the function's own ones in declaration
 * order (a macro here; an inline would colour them in reverse). The item loop indexes v->inv, so its pointer is the
 * compiler's own strength-reduced temporary. `v` is set through a reference (as an inline's result it would be coloured
 * after `b`). buf[idx] and *q are read twice, which makes the address and the value compiler temporaries. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
struct ItemInfo { u32 w0; u32 flags; };
extern "C" {
extern char lbl_8036B100[]; /* allocation name */
void fn_80114B44(Map*, int, int);
void* fn_80078CCC(int, const char*, int);
void DCZeroRange(void*, u32);
void fn_80078E24(void*);
int fn_8012BA20(Unit*, u8*);
u8 fn_801107C0(u8*, Unit*);
u8 fn_80110DA8(Inv*);
ItemInfo* fn_801116B8(Inv*);
int fn_80123998(Unit*);
int fn_8012386C(Unit*);
void fn_80170910(Unit*, Inv*);
s8 fn_8012408C(Unit*);
void fn_80165F94(Unit*, int, int);
}
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
static inline void UnitAt(int id, Unit*& r) {
    id = (u8)id;
    if (id) {
        r = &lbl_804CB810[id - 1];
    } else {
        r = 0;
    }
}
static inline BOOL SameTeam(u8* a, u8* b, int w) { return (u8)fn_8010E398(a, b) == w; }
/* longest range of the weapon in `v`'s hands, 0 for an empty slot */
static inline u8 Range(Inv* p, Unit* v) { return p->item ? fn_801107C0(p->item, v) : 0; }

/* spread the attack power of `v` with weapon `W` over buf */
#define SPREAD(W) \
    { \
        u16 pow; \
        int vx; \
        int vy; \
        int rng; \
        int x0; \
        int x1; \
        int y1; \
        int yy; \
        int xx; \
        fn_80165F94(v, 6, -1); \
        pow = fn_80110DA8(W); \
        pow += (fn_801116B8(W)->flags & 0x202) ? fn_80123998(v) : fn_8012386C(v); \
        if (pow != 0) { \
            fn_80170910(v, W); \
            vx = v->x; \
            vy = v->y; \
            rng = fn_8012408C(v) + Range(W, v); \
            x0 = vx - rng; \
            if (x0 < m->x0) { \
                x0 = m->x0; \
            } \
            yy = vy - rng; \
            if (yy < m->y0) { \
                yy = m->y0; \
            } \
            x1 = vx + rng; \
            if (x1 > m->x1 - 1) { \
                x1 = m->x1 - 1; \
            } \
            y1 = vy + rng; \
            if (y1 > m->y1 - 1) { \
                y1 = m->y1 - 1; \
            } \
            for (; yy <= y1; yy++) { \
                for (xx = x0; xx <= x1; xx++) { \
                    if (rng >= ABS(vx - xx) + ABS(vy - yy) && m->g4[(s8)xx + (s8)yy * 0x40] != 0) { \
                        int idx = xx + yy * lbl_803EC898.w; \
                        if (pow > 0xFF) { \
                            pow = 0xFF; \
                        } \
                        buf[idx] = Max(buf[idx], (u8)pow); \
                        dirty = 1; \
                    } \
                } \
            } \
        } \
    }

extern "C" void fn_80167704(u8* team) {
    Map* m = &lbl_803EC898;
    int size;
    u8* buf;
    BOOL dirty;
    int y;
    int x;
    Unit* v;
    Inv* a; /* strongest melee weapon */
    Inv* b; /* strongest ranged weapon */
    int i;
    fn_80114B44(m, 8, 0);
    size = ((s16)(lbl_803EC898.w * m->h) + 0x1F) & ~0x1F;
    buf = (u8*)fn_80078CCC(size, lbl_8036B100, 0);
    DCZeroRange(buf, size);
    dirty = 0;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (m->ter[0][(s8)x + (s8)y * 0x40]) {
                UnitAt(m->ter[0][(s8)x + (s8)y * 0x40], v);
                if (SameTeam(v->team, team, 1) && !(v->flags10C & 0x9D)) {
                    a = 0;
                    b = 0;
                    for (i = 0; i < 7; i++) {
                        Inv* p = &v->inv[i];
                        if (!p || !p->item) {
                            break;
                        }
                        if (fn_8012BA20(v, p->item)) {
                            if (Range(p, v) > 1) {
                                if (!b || Range(p, v) > Range(b, v) || (Range(p, v) == Range(b, v) && fn_80110DA8(p) > fn_80110DA8(b))) {
                                    b = p;
                                }
                            } else {
                                if (!a || fn_80110DA8(p) > fn_80110DA8(a)) {
                                    a = p;
                                }
                            }
                        }
                    }
                    if (a || b) {
                        if (a) SPREAD(a)
                        if (b) SPREAD(b)
                        if (dirty) {
                            int yy;
                            int xx;
                            for (yy = m->y0; yy <= m->y1 - 1; yy++) {
                                for (xx = m->x0; xx <= m->x1 - 1; xx++) {
                                    u8* q = &buf[xx + yy * lbl_803EC898.w];
                                    if (*q) {
                                        u32 t = *q + m->g3[(s8)xx + (s8)yy * 0x40];
                                        if (t > 0xFF) {
                                            t = 0xFF;
                                        }
                                        m->g3[(s8)xx + (s8)yy * 0x40] = (u8)t;
                                        *q = 0;
                                    }
                                }
                            }
                            dirty = 0;
                        }
                    }
                }
            }
        }
    }
    fn_80078E24(buf);
}
