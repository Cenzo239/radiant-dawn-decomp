#ifndef RE_800E5DE4_SLOTTBL_H
#define RE_800E5DE4_SLOTTBL_H

#include "game/rE_800E5DE4/types.h"

/* Fixed table of 0x28-byte slots (fn_80105154..fn_801059B0): a slot is free when its first word is NULL (guessed). */
typedef struct SlotEnt {
    void* key;    /* 0x00 */
    u8 b4;        /* 0x04 */
    u8 f5 : 1;    /* 0x05 */
    u8 r5 : 7;
    u8 pad6[0x22];
} SlotEnt;

typedef struct SlotTbl {
    s32 count;     /* 0x00 */
    SlotEnt* ents; /* 0x04 */
} SlotTbl;

#endif
