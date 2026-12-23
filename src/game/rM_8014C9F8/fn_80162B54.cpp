/* AI: target filter functor, fn_80162B54: is v on the wanted side, does fn_8011F1A8 accept it, and would
   the unit hurt it? The last test sets up a battle between the unit with its best weapon and v with its
   equipped one (fn_800269E4, fn_8002742C) and reads the attacker's damage and hit rate.
   Proposed name: CanDamageFilter::check.
   What makes it match:
   - the functor is `const`, like in the other filters of this file group (fn_80162D24, fn_801625EC);
   - the two battle records are compound literals in the call, so the second one is built first;
   - damage and hit test are small inlines; in one expression the two factors swap registers. */
#include "game/rM_8014C9F8/ai.h"

struct SideFilter {
    void* vt;
    Unit* u;   /* 0x4 */
    u8 side;   /* 0x8 */
};

/* One side of a battle to set up; layout from fn_800269E4.cpp. */
struct Spec {
    Unit* u;   /* 0x0 */
    s8 x;      /* 0x4 */
    s8 y;      /* 0x5 */
    s8 idx;    /* 0x6, inventory index of the weapon, or -1 */
    u8 f7;     /* 0x7 */
    void* item; /* 0x8, explicit weapon instead of idx */
    u8 fc;     /* 0xC */
    u8 padD[3];
};

/* Working copy of a unit in a battle, with the values computed for it. */
struct BattleUnit {
    u8 pad0[0x448];
    s16 atk;   /* 0x448 */
    s16 def;   /* 0x44A */
    u8 pad44C[0x452 - 0x44C];
    s16 hit;   /* 0x452 */
    u8 pad454[0x4A0 - 0x454];
};

struct Battle {
    BattleUnit a; /* 0x000, attacker */
    BattleUnit d; /* 0x4A0, defender */
};

extern "C" {

extern Battle lbl_803C8E80;
extern int fn_8010E398(void*, void*);
extern s8 fn_80127520(Unit*);  /* index of the equipped weapon */
extern int fn_8016D144(Unit*);  /* index of the best usable weapon */
extern void fn_800269E4(Battle*, const Spec&, const Spec&);
extern void fn_8002742C(Battle*, int);

static inline BOOL SideTest(Unit* me, u8 side, Unit* v) {
    BOOL r = 0;
    switch (side) {
    case 0:
        r = (u8)fn_8010E398(me->team, v->team) == 0;
        break;
    case 1:
        r = (u8)fn_8010E398(me->team, v->team) == 1;
        break;
    case 2:
        r = (u8)fn_8010E398(me->team, v->team) == 2;
        break;
    case 3:
        r = 1;
        break;
    }
    return r;
}

static inline int Damage(const Battle* b) { return b->a.atk - b->d.def; }
static inline BOOL CanHit(const Battle* b) { return b->a.hit != 0; }

#pragma use_lmw_stmw off
BOOL fn_80162B54(const SideFilter* f, Unit* v) {
    BOOL ok = SideTest(f->u, f->side, v);
    if (!ok) {
        return 0;
    }
    if (fn_8011F1A8(f->u, v) == 0) {
        return 0;
    }
    fn_800269E4(&lbl_803C8E80,
                (Spec){f->u, f->u->x, f->u->y, fn_8016D144(f->u), 1, NULL, 0},
                (Spec){v, v->x, v->y, fn_80127520(v), 1, NULL, 0});
    fn_8002742C(&lbl_803C8E80, 0xF);
    return Damage(&lbl_803C8E80) * CanHit(&lbl_803C8E80) > 0;
}

}
