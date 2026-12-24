/* The trial maps (processes "E_TrialMenu" and "E_TrialResult", 0x801ADE00..0x801B00A8): the menu that chooses one and the
 * screen with its result. The types and the string pool (.rodata 0x8036D68C) that the per-function files of this original
 * file share. It defines data, so only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RF_8017F400_U_801ADE00_H
#define RF_8017F400_U_801ADE00_H
#include "game/rF_8017F400/types.h"

/* A hand and the light bar beside it */
typedef struct TrialCursor {
    u8 show;      /* 0x00 */
    u8 active;    /* 0x01: last argument of the functions that draw it; 0 while the other cursor has the keys */
    s16 sel;      /* 0x02: the choice */
    s16 x;        /* 0x04, 0x06: as drawn */
    s16 y;
    s16 moveTime; /* 0x08: frames left of its move (of 4) */
    s16 fromX;    /* 0x0A, 0x0C: start and 0x0E, 0x10: end of the move */
    s16 fromY;
    s16 toX;
    s16 toY;
} TrialCursor;

/* The menu's data, 0x210 bytes: made by fn_801B0000 */
typedef struct TrialMenu {
    void* arch;            /* 0x000: its pictures, window/trialmenu.tpl */
    TrialCursor cursor[2]; /* 0x004: in the list of the maps; 0x016: in the window that asks about the chosen one, at
                              0 (yes) or 1 (no) */
    char help[0x60];       /* 0x028: the line of key help */
    u8 confirm;            /* 0x088: 0 the list, 1 the window */
    s8 pic;                /* 0x089: the picture (a tile, + 4) of the chosen map */
    s8 oldPic;             /* 0x08A: the one before it, under it; -1: none */
    u8 pad8B;
    s16 picAlpha;          /* 0x08C: the picture fades in */
    s16 shade;             /* 0x08E: alpha of the dark layer under the window (0..0x80) */
    f32 open;              /* 0x090: size of the window (0..1) */
    u8 count;              /* 0x094: number of maps */
    u8 lineCount;          /* 0x095: lines of the chosen map's explanation */
    u8 pad96[2];
    const char* name[6];   /* 0x098: message ids of the maps' names */
    const char* text[6];   /* 0x0B0: and of their explanations */
    u8 map[6];             /* 0x0C8: picture of each map; its chapter is 0x5B + this */
    char line[5][0x40];    /* 0x0CE: the explanation, cut into lines by fn_801ADE00 */
} TrialMenu;

typedef struct TrialMenuProc {
    u8 proc[0x30];
    TrialMenu* menu; /* 0x30 */
} TrialMenuProc;

/* The data of the result, 0x18 bytes: made by fn_801B0054 */
typedef struct TrialResult {
    u32 state;  /* 0x00: 0 at the start, 1 waits for a key */
    u32 unk4;   /* 0x04: only set to 0 */
    s64 time;   /* 0x08: play time, from the save (+0xA8) */
    void* arch; /* 0x10: its pictures, window/achieve.cms */
} TrialResult;

typedef struct TrialResultProc {
    u8 proc[0x30];
    TrialResult* result; /* 0x30 */
    void* draw;          /* 0x34: the process that draws it, with fn_801AFEB0 */
} TrialResultProc;

extern "C" {
extern void fn_801ADE00(TrialMenu* m);
/* the functions that the scripts call */
extern void fn_801ADED4(TrialMenuProc* p);
extern void fn_801AEA74(TrialMenuProc* p);
extern void fn_801AEB78(TrialMenuProc* p);
extern void fn_801AEC38(TrialMenuProc* p);
extern void fn_801AEDC4(TrialMenuProc* p);
extern void fn_801AEE9C(TrialMenuProc* p);
extern void fn_801AF040(TrialMenuProc* p);
extern void fn_801AF078(TrialResultProc* p);
extern void fn_801AFF0C(TrialResultProc* p);
extern void fn_801AFF9C(TrialResultProc* p);
/* the drawing of the result: fn_801AFEB0 calls the other two */
extern void fn_801AFEB0(TrialResultProc* p);
extern void fn_801AF104(TrialResult* r);
extern void fn_801AF2A8(TrialResult* r, f32 x, f32 y);
}

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void TrialStrings(const char** p) {
    p[0] = "MTM_NAVI_SELECT";                               /* 0x000 */
    p[1] = "MTM_NAVI_OK";                                   /* 0x010 */
    p[2] = "MTM_YES";                                       /* 0x01C */
    p[3] = "MTM_NO";                                        /* 0x024 */
    p[4] = "MTM_TRI_MAP1";                                  /* 0x02B */
    p[5] = "MTM_TRI_MAP1_EX";                               /* 0x038 */
    p[6] = "MTM_TRI_MAP2";                                  /* 0x048 */
    p[7] = "MTM_TRI_MAP2_EX";                               /* 0x055 */
    p[8] = "MTM_TRI_MAP3";                                  /* 0x065 */
    p[9] = "MTM_TRI_MAP3_EX";                               /* 0x072 */
    p[10] = "MTM_TRI_MAP4";                                 /* 0x082 */
    p[11] = "MTM_TRI_MAP4_EX";                              /* 0x08F */
    p[12] = "MTM_TRI_MAP5";                                 /* 0x09F */
    p[13] = "MTM_TRI_MAP5_EX";                              /* 0x0AC */
    p[14] = "MTM_TRI_MAP6";                                 /* 0x0BC */
    p[15] = "MTM_TRI_MAP6_EX";                              /* 0x0C9 */
    p[16] = "window/trialmenu.tpl";                         /* 0x0D9 */
    p[17] = "%s%s %s%s %s%s";                               /* 0x0EE */
    p[18] = "MTM_SELECT";                                   /* 0x0FD */
    p[19] = "MTM_DECIDE";                                   /* 0x108 */
    p[20] = "MTM_RETURN";                                   /* 0x113 */
    p[21] = "SFX_SYS_SELECT1";                              /* 0x11E */
    p[22] = "SFX_SYS_CANCEL1";                              /* 0x12E */
    p[23] = "SFX_SYS_CURSOR_WINDOW_MOVE1";                  /* 0x13E */
    p[24] = "SFX_SYS_ATT_WINDOW_OPEN1";                     /* 0x15A */
    p[25] = "MTM_CANCEL";                                   /* 0x173 */
    p[26] = "SFX_SYS_SELECT3";                              /* 0x17E */
    p[27] = "SFX_SYS_CURSOR_WINDOW_MOVE2";                  /* 0x18E */
    p[28] = "window/achieve.cms";                           /* 0x1AA */
    p[29] = "MTM_TRI_RES_TITLE";                            /* 0x1BD */
    p[30] = "MTM_TRI_RES_COMP_TURN";                        /* 0x1CF */
    p[31] = "%d";                                           /* 0x1E5 */
    p[32] = "MTM_TRI_RES_TURN";                             /* 0x1E8 */
    p[33] = "#C01%s  #C06%02d\x81\x46%02d\x81\x46%02d";     /* 0x1F9, with wide colons */
    p[34] = "MTM_TRI_RES_PLAYTIME";                         /* 0x216 */
    p[35] = "MTM_TRI_RES_TACT_RANK";                        /* 0x22B */
    p[36] = "%c";                                           /* 0x241 */
    p[37] = "MTM_TRI_RES_ALIVE_RANK";                       /* 0x244 */
    p[38] = "MTM_TRI_RES_BTL_RANK";                         /* 0x25B */
    p[39] = "MTM_TRI_RES_TOTAL_RANK";                       /* 0x270 */
    p[40] = "#C01%s   #C06%02d\x81\x46%02d\x81\x46%02d";    /* 0x287 */
    p[41] = "";                                             /* 0x2A5 */
}
#pragma pop
#endif

#endif
