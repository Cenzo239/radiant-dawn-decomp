/* Stats from the FE10PersonGrowth table, 8011F9C4: looks the unit's person up in the table and,
   when it is there, sets the eight stats to the table's row for the unit's total level minus the
   person's and the job's bases. Returns 0 when the person has no entry (or the unit is of team
   type 1). */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

struct GrowthRow {
    u8 v[8];
};

/* 12-byte entry; the table starts with two u16 (entry count and one more) */
struct GrowthEntry {
    const char* name;
    u8 lo; /* first level of the table */
    u8 hi; /* last level */
    GrowthRow* rows;
};

extern u8 fn_80126BA4(Unit*); /* total level */
extern GrowthEntry* fn_80077064(const char*);
extern u16 fn_80109A2C(GrowthEntry**); /* reads a big-endian u16 and steps past it */
extern int fn_80291188(const char*, const char*);

/* The string pool of this part of the binary starts at lbl_80369010; these three strings come
   before "FE10PersonGrowth" (+0x1D). Delete this once the file holds the functions that use them. */
#pragma pool_strings on
#pragma readonly_strings on
const char* pool_f9c4(int i) {
    return i == 0 ? "PID_SOTHE" : i == 1 ? "gf_gameover" : "NOBTL_";
}

/* Small accessors, chained as in unit->GetPerson()->GetBaseStat(i). The registers and the order of
   the loads depend on them. */
static inline Person* GetPerson(const Unit* u) {
    return u->person;
}

static inline Job* GetJob(const Unit* u) {
    return u->job;
}

static inline int GetTeamType(const Unit* u) {
    return u->team[8];
}

static inline int GetPersonBase(const Person* p, int i) {
    return p->base[i];
}

static inline int GetJobBase(const Job* j, int i) {
    return j->base[i];
}

static inline int GetBaseStat(const Unit* u, int i) {
    return GetPersonBase(GetPerson(u), i) + GetJobBase(GetJob(u), i);
}

static inline u8 GetLastRow(const GrowthEntry* e) {
    return e->hi - e->lo;
}

/* row of a level, levels past the last one use the last row */
static inline const GrowthRow* GetRow(const GrowthEntry* e, int level) {
    int i = level - e->lo;
    if (i > GetLastRow(e)) {
        i = GetLastRow(e);
    }
    return &e->rows[(u8)i];
}

static inline u8 GetRowStat(const GrowthRow* r, int i) {
    return r->v[i];
}

static inline GrowthEntry* FindGrowth(const char* name) {
    GrowthEntry* d = fn_80077064("FE10PersonGrowth");
    if (d) {
        u16 n = fn_80109A2C(&d);
        GrowthEntry* e;
        int i;
        fn_80109A2C(&d);
        e = d;
        for (i = 0; i < n; i++, e++) {
            if (fn_80291188(name, e->name) == 0) {
                return e;
            }
        }
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw on
BOOL fn_8011F9C4(Unit* u) {
    GrowthEntry* e = 0;
    const char* name = u->person->name;
    if (GetTeamType(u) != 1) {
        e = FindGrowth(name);
    }
    if (e) {
        int level = fn_80126BA4(u);
        int a0 = GetRowStat(GetRow(e, level), 0) - GetBaseStat(u, 0);
        int a1 = GetRowStat(GetRow(e, level), 1) - GetBaseStat(u, 1);
        int a2 = GetRowStat(GetRow(e, level), 2) - GetBaseStat(u, 2);
        int a3 = GetRowStat(GetRow(e, level), 3) - GetBaseStat(u, 3);
        int a4 = GetRowStat(GetRow(e, level), 4) - GetBaseStat(u, 4);
        int a5 = GetRowStat(GetRow(e, level), 5) - GetBaseStat(u, 5);
        int a6 = GetRowStat(GetRow(e, level), 6) - GetBaseStat(u, 6);
        int a7 = GetRowStat(GetRow(e, level), 7) - GetBaseStat(u, 7);
        u->stat[0] = a0;
        u->stat[1] = a1;
        u->stat[2] = a2;
        u->stat[3] = a3;
        u->stat[4] = a4;
        u->stat[5] = a5;
        u->stat[6] = a6;
        u->stat[7] = a7;
        return 1;
    }
    return 0;
}
#pragma pop

}
