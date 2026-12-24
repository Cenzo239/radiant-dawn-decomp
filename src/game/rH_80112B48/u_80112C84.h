/* Bonds between two characters ("KiznaData"): the record and the variables of the original file 80112C84..80113370, .bss
 * 0x803EC418-0x803EC898 and .sbss 0x804CB800-0x804CB808, defined once for its per-function files (fn_80112C84.cpp,
 * fn_80112CD4.cpp, fn_80112F64.cpp). */
#ifndef RH_80112B48_U_80112C84_H
#define RH_80112B48_U_80112C84_H
#include "game/rH_80112B48/types.h"

/* Two persons (in any order) and what each gets from the other. */
struct PairEnt {
#if TARGET_PC /* host: KiznaData records used in place in the file: big-endian pointer fields */
    FE10_BP32(void) a;
    FE10_BP32(void) b;
#else
    void* a;   /* the person; in the list of the game data its name, until fn_80112C84 */
    void* b;
#endif
    u8 active; /* 1: the bond counts */
    s8 bonus;  /* support bonus while both stand side by side (fn_80112CD4) */
};

extern "C" {
extern PairEnt* lbl_804CB7E4; /* the bonds of the game data; the last record has a = 0 */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern PairEnt lbl_803EC418[0x60];
extern int lbl_804CB800;
#else
PairEnt lbl_803EC418[0x60]; /* the bonds made during the game (fn_801130D4); they are in the save file */
int lbl_804CB800;           /* how many of them there are */
#endif
}

#endif
