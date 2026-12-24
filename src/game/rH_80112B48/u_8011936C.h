/* Affinities and supports ("reliance"): the variables of the original file 8011936C..80119DC8, .bss
 * 0x80412B18-0x80413098 and .sbss 0x804CB808-0x804CB810, defined once for its per-function files (fn_8011936C.cpp,
 * fn_801197F4.cpp, fn_80119BB4.cpp). The order of the definitions is their order in memory. */
#ifndef RH_80112B48_U_8011936C_H
#define RH_80112B48_U_8011936C_H
#include "game/rH_80112B48/types.h"

/* What affinity `a` gives next to affinity `b` (ids of fn_801194FC); fn_80119424 copies the two values. */
struct Aff {
    u8 a, b, c, d;
};

/* A pair of characters (in any order) and its support level. */
struct SupEnt {
    void* a;
    void* b;
    s8 c;
};

/* The "RelianceParam" record: points a pair gets for each kind of event (fn_8011996C). */
struct SupCfg {
    u8 pad0[4];
    u8 v4;
    u8 v5;
    s8 v6;
    s8 v7;
    s8 v8;
    s8 v9;
    s8 vA;
};

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Aff lbl_80412B18[8][8];
extern SupEnt lbl_80412C18[0x60];
extern SupCfg* lbl_804CB808;
extern int lbl_804CB80C;
#else
Aff lbl_80412B18[8][8];    /* "DivineParam": one row of eight pairs for each affinity */
SupEnt lbl_80412C18[0x60]; /* the support list */
SupCfg* lbl_804CB808;
int lbl_804CB80C;          /* entries in the support list */
#endif
}

#endif
