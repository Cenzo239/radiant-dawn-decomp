/* fn_801586C8: AI battle forecast: expected damage each way, with the follow-up attack of the side that is at least
 * 4 points faster (proposed name: ForecastBattle; other names guessed). Returns flags: 1 the defender's attacks can
 * kill the attacker, 2 the attacker's can kill the defender, 4 / 8 the defender / the attacker does no damage.
 * What makes it match: the two follow-up flags are `bool` and declared first, and the speeds are locals. As `int`
 * the flags leave declaration order and the first one takes r31 instead of r23, which moves eight others by one. */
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
extern int fn_80158354(BattleStats*, BattleStats*, int, int);

#pragma use_lmw_stmw on

int fn_801586C8(BattleStats* atk, BattleStats* def, int* atkDmg, int* defDmg, int adj) {
    bool atkTwice, defTwice;
    int dealt;
    int taken = 0;
    int res = 0;
    int as = atk->speed;
    int ds = def->speed;

    atkTwice = as >= ds + 4;
    defTwice = ds >= as + 4;
    dealt = fn_80158354(atk, def, adj, 1);
    if (def->hp <= dealt) {
        res |= 2;
    } else {
        taken = fn_80158354(def, atk, adj, 0);
        if (atk->hp <= taken) {
            res |= 1;
        } else {
            if (atkTwice) {
                dealt += fn_80158354(atk, def, adj, 1);
                if (def->hp <= dealt) {
                    res |= 2;
                    goto end;
                }
            }
            if (defTwice) {
                taken += fn_80158354(def, atk, adj, 0);
                if (atk->hp <= taken) {
                    res |= 1;
                }
            }
        }
    }
end:
    if (dealt <= 0) {
        res |= 8;
    }
    if (taken <= 0) {
        res |= 4;
    }
    *atkDmg = dealt;
    *defDmg = taken;
    return res;
}
}
