/* fn_80158354: AI battle forecast: expected damage of one attack of a on d, 0 when it cannot do damage (proposed
 * name: ExpectedDamage; other names guessed). A critical hit does triple damage; a weapon with item flag 0x100
 * strikes twice, so every hit / critical combination of the two strikes is weighted. With adj set the chances are
 * bent first: critical^1.5, and hit^0.5 for the AI's own attack (own) or hit^2 for the other side's.
 * What makes it match: the chances of two tries come from small inlines, and the double-strike cases are computed in
 * the order 2 / 0 / 1 criticals (temporaries created later get their register first). The single-strike branch
 * names the complement of the critical chance; written in place it lands in another register. */
#include "game/rM_8014C9F8/types.h"

/* Working copy of a unit for the battle forecast, with the combat values computed for it. */
struct BattleStats {
    u8 pad0[0x114];
    s8 hp;     /* 0x114 */
    u8 pad115[0x448 - 0x115];
    s16 atk;   /* 0x448 */
    s16 def;   /* 0x44A */
    s16 speed; /* 0x44C */
    u8 pad44E[0x452 - 0x44E];
    s16 hit;   /* 0x452, percent, avoid already subtracted */
    u8 pad454[0x458 - 0x454];
    s16 crit;  /* 0x458, percent */
};

extern "C" {
extern void* fn_80030CBC(BattleStats*);            /* equipped item */
extern u64* fn_801116B8(void*);                    /* item flags */
extern double fn_80295AA4(double, double);         /* pow */

#define CLAMP01(x) \
    if (x > 1.0f) { \
        x = 1.0f; \
    } \
    if (x < 0.0f) { \
        x = 0.0f; \
    }

static inline f32 Powf(f32 x, f32 y) {
    return fn_80295AA4(x, y);
}

/* Chances that both, neither or exactly one of two tries of chance p succeed. */
static inline f32 Both(f32 p) {
    return p * p;
}

static inline f32 Neither(f32 p) {
    return (1.0f - p) * (1.0f - p);
}

static inline f32 OnlyOne(f32 p) {
    return 1.0f - Both(p) - Neither(p);
}

int fn_80158354(BattleStats* a, BattleStats* d, int adj, int own) {
    BOOL twice = (*fn_801116B8(fn_80030CBC(a)) & 0x100) != 0;
    f32 dmg = a->atk - d->def;
    f32 crit;
    f32 hit;
    f32 r;

    if (dmg <= 0.0f) {
        return 0;
    }

    crit = 0.01f * a->crit;
    if (adj) {
        CLAMP01(crit);
        if (own) {
            crit = Powf(crit, 1.5f);
        } else {
            crit = Powf(crit, 1.5f);
        }
    }
    CLAMP01(crit);

    hit = 0.01f * a->hit;
    if (adj) {
        CLAMP01(hit);
        if (own) {
            hit = Powf(hit, 0.5f);
        } else {
            hit = Powf(hit, 2.0f);
        }
    }
    CLAMP01(hit);

    if (twice) {
        /* pHC: H of the two strikes hit, C of those are critical */
        f32 hit2 = Both(hit);
        f32 hit1 = OnlyOne(hit);
        f32 p22 = hit2 * Both(crit);
        f32 p20 = hit2 * Neither(crit);
        f32 p21 = 2.0 * hit2 * crit * (1.0 - crit);
        f32 p11 = hit1 * crit;
        f32 p10 = hit1 * (1.0f - crit);
        CLAMP01(p22);
        CLAMP01(p21);
        CLAMP01(p20);
        CLAMP01(p11);
        CLAMP01(p10);
        r = p22 * (3.0f * dmg + 3.0f * dmg) + p21 * (3.0f * dmg + dmg) + p20 * (dmg + dmg) + 3.0f * dmg * p11
            + dmg * p10;
    } else {
        f32 noCrit = 1.0f - crit;
        f32 p1 = hit * crit;
        f32 p0 = hit * noCrit;
        CLAMP01(p1);
        CLAMP01(p0);
        r = 3.0f * dmg * p1 + dmg * p0;
    }
    return r;
}
}
