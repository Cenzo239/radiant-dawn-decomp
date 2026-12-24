/* The bonus experience of a chapter (process "E_ArchieveDisp" in the game's spelling, 0x801846D0..0x8018574C): the types
 * and the string pool (.rodata 0x8036BC00) that the per-function files of this original file share. The script of the
 * process is defined in fn_801855C8.cpp. Only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RF_8017F400_U_801846D0_H
#define RF_8017F400_U_801846D0_H
#include "game/rF_8017F400/types.h"

/* The awards of the chapter, filled by fn_8008DA3C; fn_8008D750 returns the one there is */
typedef struct BonusTally {
    char name[8][0x20]; /* 0x000 */
    int amount[8];      /* 0x100 */
    int seen;           /* 0x120: how many awards, those that gave nothing too */
    int count;          /* 0x124: how many gave something: the entries above */
    int base;           /* 0x128: what the party had before */
} BonusTally;

/* The process */
typedef struct ArchieveProc {
    u8 proc[0x30];
    int state;    /* 0x30: 0 start, 1..5 the amount of award state - 1 counts up, 6 waits for a key */
    int timer;    /* 0x34: frames since that amount is complete */
    int shown[5]; /* 0x38: the amounts as drawn */
    int sum;      /* 0x4C: their sum; fn_801854B4 clears it with them */
    int total;    /* 0x50: the bonus experience of the party */
    s16 step[6];  /* 0x54: what an amount grows by in a frame: its square root */
    void* arch;   /* 0x60: the pictures, window/achieve/achieve.cms */
} ArchieveProc;

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
extern "C" {
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void ArchieveStrings(const char** p) {
    p[0] = "%6d";                    /* 0x00 */
    p[1] = "MS_ACH_GOUKEI";          /* 0x04 */
    p[2] = "P";                      /* 0x12 */
    p[3] = "window/achieve/achieve"; /* 0x14 */
    p[4] = ".cms";                   /* 0x2B */
    p[5] = "SFX_SYS_EVT_EXP_UP1";    /* 0x30 */
}
#pragma pop
}
#endif

#endif
