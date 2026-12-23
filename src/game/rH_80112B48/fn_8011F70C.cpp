/* Automatic levels (8011F70C): adds the chapter's bonus levels for the current difficulty (only for
   team type 1), capped by the job's top level, and that many growths, varied a little at random, to
   each stat. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_803CAB38[];
extern void* fn_8006074C(void*);
extern int fn_80092C84(void*);
extern int fn_80089C88(int); /* random, 0..n-1 */

/* Small accessors, chained at every use as in unit->GetPerson()->GetBaseLevel(). The registers
   depend on it: naming the base level or the top level in a local swaps them. */
static inline Person* GetPerson(Unit* u) {
    return u->person;
}

static inline Job* GetJob(Unit* u) {
    return u->job;
}

static inline s8 GetBaseLevel(Person* p) {
    return *(s8*)((u8*)p + 0x1e);
}

static inline u8 GetTopLevel(Job* j) {
    return j->fb;
}

/* n levels of a growth percentage, scaled by 90..109 % at random */
static inline int Share(int a) {
    int r = 10 - fn_80089C88(20);
    return a * (100 - r) / 10000;
}

#pragma push
#pragma use_lmw_stmw on
BOOL fn_8011F70C(Unit* u) {
    int n = fn_80092C84(fn_8006074C(lbl_803CAB38));
    u8* g;
    s16 a7, a6, a5, a4, a3, a2, a1, a0;
    if (u->team[8] != 1) {
        n = 0;
    }
    /* Unit +0xFE is the level here (named gauge in unit.h) */
    n += u->gauge - GetBaseLevel(GetPerson(u));
    if (n > GetTopLevel(GetJob(u)) - GetBaseLevel(GetPerson(u))) {
        n = GetTopLevel(GetJob(u)) - GetBaseLevel(GetPerson(u));
    }
    u->gauge = n + GetBaseLevel(GetPerson(u));
    if (u->team[8] == 1) {
        g = (u8*)u->job + 0x10c;
    } else {
        g = (u8*)u->person + 0x2a;
    }
    a0 = n * g[0];
    a1 = n * g[1];
    a2 = n * g[2];
    a3 = n * g[3];
    a4 = n * g[4];
    a5 = n * g[5];
    a6 = n * g[6];
    a7 = n * g[7];
    u->stat[0] += Share(a0);
    u->stat[1] += Share(a1);
    u->stat[2] += Share(a2);
    u->stat[3] += Share(a3);
    u->stat[4] += Share(a4);
    u->stat[5] += Share(a5);
    u->stat[6] += Share(a6);
    u->stat[7] += Share(a7);
    return 1;
}
#pragma pop

}
