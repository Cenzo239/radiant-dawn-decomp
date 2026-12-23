/* Class change (names guessed), 8011FFD0: drops the skills bound to the old class (slot kind 1),
   moves the unit to the next class, copies its skill list, adds its promotion gains to the eight
   stats and then the difference of the two classes' bases, so the visible totals never drop, makes
   sure the unit has skill lbl_804CA5BC (adding lbl_804CA6F8 if not), raises the twelve weapon ranks
   to the new class minimums, sets the level to 1 and refreshes the HP.

   What the match needs: the stat block as a class with operators, the job read through GetJob() at
   every use after the change, and the rank pointer taken from GetRanks() inside the loop.
   JobC/UnitC describe the same memory as Job/Unit in unit.h. */
#include "game/rH_80112B48/types.h"

struct Stat8 {
    s8 v[8];

    Stat8& operator+=(const Stat8& o) {
        v[0] += o.v[0];
        v[1] += o.v[1];
        v[2] += o.v[2];
        v[3] += o.v[3];
        v[4] += o.v[4];
        v[5] += o.v[5];
        v[6] += o.v[6];
        v[7] += o.v[7];
        return *this;
    }

    Stat8 operator-(const Stat8& o) const {
        Stat8 t = *this;
        t.v[0] -= o.v[0];
        t.v[1] -= o.v[1];
        t.v[2] -= o.v[2];
        t.v[3] -= o.v[3];
        t.v[4] -= o.v[4];
        t.v[5] -= o.v[5];
        t.v[6] -= o.v[6];
        t.v[7] -= o.v[7];
        return t;
    }
};

struct Slot {
    u8* item;
    u8 kind;
    u8 flags;
    u8 pad[2];
};

struct JobC {
    u8 pad0[0x14];
    JobC* next;        /* 0x14 */
    u8 pad18[0x24 - 0x18];
    Slot skills[1];    /* 0x24 */
    u8 pad2C[0xB8 - 0x2C];
    s16 rank[12];      /* 0xB8: weapon rank minimums */
    u8 padD0[0xFC - 0xD0];
    Stat8 base;        /* 0xFC */
    u8 pad104[0x114 - 0x104];
    Stat8 gain;        /* 0x114: promotion gains */
};

struct UnitC {
    u8 pad0[0xF0];
    JobC* job;         /* 0xF0 */
    u8 padF4[0xFE - 0xF4];
    s8 level;          /* 0xFE */
    u8 padFF[0x108 - 0xFF];
    u64 flags;         /* 0x108 */
    u8 pad110[0x119 - 0x110];
    Stat8 stat;        /* 0x119 */
    u8 pad121[0x12C - 0x121];
    Slot skills[18];   /* 0x12C */
    u8 pad1BC[0x2D4 - 0x1BC];
    s16 rank[16];      /* 0x2D4: weapon ranks */
};

static inline JobC* GetJob(const UnitC* u) {
    return u->job;
}

static inline const s16* GetRanks(const UnitC* u) {
    return u->rank;
}

static inline s16 GetMinRank(const JobC* j, u8 type) {
    return j->rank[type];
}

extern "C" {

extern void* lbl_804CA5BC;
extern void* lbl_804CA6F8;
int fn_8011B77C(Slot*, void*);
void fn_8011B32C(Slot*, u8*);
void fn_8011B958(Slot*, Slot*);
void fn_8011A36C(Slot*);
void fn_8011B430(Slot*, void*);
void fn_80126B80(UnitC*, int);
int fn_801237EC(UnitC*);
void fn_80126D9C(UnitC*, s16);

#pragma push
#pragma use_lmw_stmw on
void fn_8011FFD0(UnitC* u) {
    JobC* old = u->job;
    Slot* q;
    int i;
    for (i = 0, q = u->skills; i < 18; i++, q++) {
        if (q && q->item && q->kind == 1) {
            fn_8011B32C(u->skills, q->item);
        }
    }
    u->job = u->job->next;
    fn_8011B958(u->skills, u->job->skills);
    fn_8011A36C(u->skills);
    u->stat += GetJob(u)->gain;
    u->stat += old->base - GetJob(u)->base;
    if (!fn_8011B77C(u->skills, lbl_804CA5BC)) {
        fn_8011B430(u->skills, lbl_804CA6F8);
        fn_8011A36C(u->skills);
    }
    for (u8 k = 0; k < 12; k++) {
        const s16* ranks = GetRanks(u);
        if (ranks[k] < GetMinRank(GetJob(u), k)) {
            u->rank[k] = GetMinRank(GetJob(u), k);
        }
    }
    u->level = 1;
    fn_80126B80(u, 0);
    u->flags &= ~(u64)0x40000;
    fn_80126D9C(u, fn_801237EC(u));
}
#pragma pop

}
