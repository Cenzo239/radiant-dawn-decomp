/* The terrain window of the map (process "E_TerInfo", 0x801ABC34..0x801AD514): the terrain under the cursor, the goals of
 * the chapter and the turn. The type of the process and the string pool (.rodata 0x8036D57C) that the per-function files
 * of this original file share. It defines data, so only files whose functions are all in this unit include it. Names are
 * guesses. */
#ifndef RF_8017F400_U_801ABC34_H
#define RF_8017F400_U_801ABC34_H
#include "game/rF_8017F400/types.h"

/* The numbers of a terrain */
typedef struct TerBonus {
    s8 a;            /* 0x0: beside the pictures 0xB, 0xC and 0xD */
    s8 b;
    s8 c;
    u8 pad3[4];
    u8 flags;        /* 0x7: 1: the window shows dashes */
} TerBonus;

/* Record of a terrain, from fn_8010B240 */
typedef struct TerInfo {
    u8 pad0[8];
    TerBonus* bonus; /* 0x8 */
} TerInfo;

/* The process, set up by fn_801AD11C */
typedef struct TerWin {
    u8 proc[0x30];
    f32 x;                     /* 0x30: place of the window: it comes from the left */
    f32 y;                     /* 0x34 */
    void* arch;                /* 0x38: its pictures, window/terrain/terrain.cms */
    u8 unk3C;                  /* 0x3C: only set to 0 */
    u8 alpha;                  /* 0x3D: 0 (hidden) .. maxAlpha */
    u8 time;                   /* 0x3E: 0 (hidden) .. length (shown) */
    u8 maxAlpha;               /* 0x3F */
    u8 length;                 /* 0x40: frames that it takes to come or go */
    u8 pad41;
    u16 enemies;               /* 0x42: how many defeated enemies end the chapter, 0: no such goal; from the chapter's
                                  event script (GetDieEnemyNumToComplete) */
    u16 weapon[4];             /* 0x44: the siege weapons, looked up when one is first drawn: their item numbers */
    const char* weaponName[4]; /* 0x4C: and names */
} TerWin;

extern "C" {
extern void* lbl_803891A4[]; /* script of the process, defined in fn_801ACD98.cpp */

extern void fn_801ABC34(void* arch, TerInfo* ter, int x, int y);
extern void fn_801AC084(TerWin* d, void* arch, int a, f32 x, f32 y);
extern void fn_801AC7AC(void* arch, int n, int a, f32 x, f32 y);
extern void fn_801AC8BC(void* arch, int a, const char* s, int f, f32 x, f32 y);
extern void fn_801AC9D8(void* arch, int n, int a, f32 x, f32 y);
extern void fn_801ACB9C(void);
extern void fn_801ACD98(TerWin* d);
extern void fn_801AD11C(TerWin* p);
extern void fn_801AD208(TerWin* p);
extern void fn_801AD21C(TerWin* p);
extern void fn_801AD304(TerWin* p);
extern void fn_801AD3E4(TerWin* p);
extern void fn_801AD400(TerWin* p);
}

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void TerWinStrings(const char** p) {
    p[0] = "--";                               /* 0x00 */
    p[1] = "%d";                               /* 0x03 */
    p[2] = "??";                               /* 0x06 */
    p[3] = "????";                             /* 0x09 */
    p[4] = "%s %d";                            /* 0x0E */
    p[5] = "MTERR_VIT";                        /* 0x14 */
    p[6] = "MP_POW";                           /* 0x1E */
    p[7] = "0";                                /* 0x25 */
    p[8] = "MTERR_REST";                       /* 0x27 */
    p[9] = "%2d";                              /* 0x32 */
    p[10] = "IID_LONGARCH";                    /* 0x36 */
    p[11] = "IID_IRONARCH";                    /* 0x43 */
    p[12] = "IID_KILLERARCH";                  /* 0x50 */
    p[13] = "IID_ONAGER";                      /* 0x5F */
    p[14] = "MT_\x83\x41\x81\x5B\x83\x60\x82\xEB"; /* 0x6A: MT_achiro (long archer) */
    p[15] = "MT_\x83\x41\x81\x5B\x83\x60\x82\xA0"; /* 0x76: MT_achia (iron archer) */
    p[16] = "MT_\x83\x41\x81\x5B\x83\x60\x82\xAB"; /* 0x82: MT_achiki (killer archer) */
    p[17] = "MT_\x93\x8A\x90\xCE\x8A\xED";     /* 0x8E: MT_tosekiki (onager) */
    p[18] = "\x83\x56\x83\x85\x81\x5B\x83\x5E\x81\x5B\x96\xA2\x94\x7A\x92\x75!"; /* 0x98: "no shooter placed!" */
    p[19] = "#O%s";                            /* 0xAA */
    p[20] = "#O%4d";                           /* 0xAF */
    p[21] = "";                                /* 0xB5 */
    p[22] = "MW_\x8E\x63\x82\xE8";             /* 0xB6: MW_nokori (left over) */
    p[23] = "window/terrain/terrain";          /* 0xBE */
    p[24] = ".cms";                            /* 0xD5 */
    p[25] = "GetDieEnemyNumToComplete";        /* 0xDA */
}
#pragma pop
#endif

#endif
