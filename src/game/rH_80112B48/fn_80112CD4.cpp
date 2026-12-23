/*
 * fn_80112CD4: support-pair bonus of a unit: the sum of the bonuses of every active pair the unit's
 * person belongs to. A pair is active when both units exist, are adjacent (walls included) and are
 * on the same team. The first list is the null-terminated table at lbl_804CB7E4, the second the
 * lbl_804CB800 entries at lbl_803EC418.
 * Levers: the pair test as an inline taking the two lookup results, fn_80116DB8 with s8 parameters,
 * and one more inline level around the test in the first loop (it decides the register of the saved
 * map flag).
 */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off
extern "C" {
struct PairEnt {
    void* a;
    void* b;
    u8 active;
    s8 bonus;
};
extern PairEnt* lbl_804CB7E4;
extern PairEnt lbl_803EC418[];
extern int lbl_804CB800;
extern u32 lbl_804CB700;
extern Map lbl_803EC898;
extern Unit* fn_8012CECC(void*);
extern u8 fn_80126F34(Unit*, Unit*);
extern int fn_80116DB8(Map*, s8, s8, s8, s8);

static inline bool SwapFlag(Map* m, bool v)
{
    bool old = m->unk2623D != 0;
    m->unk2623D = v;
    return old;
}

static inline void SetFlag(Map* m, bool v)
{
    m->unk2623D = v;
}

static inline BOOL IsActive(Unit* a, Unit* b)
{
    if (!a || !b) return 0;
    if (fn_80126F34(a, b) != 1) return 0;
    bool old = SwapFlag(&lbl_803EC898, false);
    if (!fn_80116DB8(&lbl_803EC898, a->x, a->y, b->x, b->y)) return 0;
    SetFlag(&lbl_803EC898, old);
    return a->team == b->team;
}

static inline BOOL IsPairActive(Unit* a, Unit* b)
{
    return IsActive(a, b);
}

#pragma push
#pragma use_lmw_stmw on
s8 fn_80112CD4(Unit* u, int k)
{
    int n = 0;
    if (lbl_804CB700 & 0x20000) return 0;

    PairEnt* e;
    int i;
    for (e = lbl_804CB7E4; e->a; e++) {
        if (e->active == 1 && (u->person == e->a || u->person == e->b) && k == 0) {
            if (IsPairActive(fn_8012CECC(e->a), fn_8012CECC(e->b))) {
                n += e->bonus;
            }
        }
    }
    e = lbl_803EC418;
    for (i = 0; i < lbl_804CB800; e++, i++) {
        if (e->active == 1 && (u->person == e->a || u->person == e->b) && k == 0) {
            if (IsActive(fn_8012CECC(e->a), fn_8012CECC(e->b))) {
                n += e->bonus;
            }
        }
    }
    return n;
}
#pragma pop
}
