/* The state of the battle ("E_Jyokyo", from the menu of the map) and its small map alone ("E_JyokyoMap"), 0x801A4068..
 * 0x801A7D34: the types, the variables (.sbss 0x804CB960, 0x804CB964) and the string pool (.rodata 0x8036D22C) that the
 * per-function files of this original file share. It defines data, so only files whose functions are all in this unit
 * include it. Names are guesses. */
#ifndef RF_8017F400_U_801A4068_H
#define RF_8017F400_U_801A4068_H
#include "game/rF_8017F400/types.h"

/* A line of a side's window: the units of one group */
typedef struct JyokyoLine {
    int side;                 /* 0x00: index of the window */
    int row;                  /* 0x04: place in it */
    int group;                /* 0x08: the units' byte 0xFD */
    const char* name;         /* 0x0C */
    int count;                /* 0x10: how many units */
    void* unit;               /* 0x14: their leader (flag 0x100), if it is on the map */
    void* mark;               /* 0x18: the leader's mark on the small map (EID_POINT_APP) */
    struct JyokyoLine* prev;  /* 0x1C, 0x20: the lines of all windows, from top to bottom */
    struct JyokyoLine* next;
} JyokyoLine;

/* The window of a side */
typedef struct JyokyoSide {
    int side;                 /* 0x00 */
    f32 x;                    /* 0x04 */
    f32 y;                    /* 0x08 */
    int n;                    /* 0x0C */
    JyokyoLine line[5];       /* 0x10 */
} JyokyoSide;

/* The screen's data, 0x35C bytes: made by fn_801A7B20 and fn_801A7BE0, which keep it at +0x30 of the process too */
typedef struct Jyokyo {
    u8 done;                  /* 0x000: fn_801A77A0 has run */
    u8 pad1[3];
    u32 show;                 /* 0x004: sides on the map: 1 side 0, 2 side 3, 4 side 1, 8 side 2 */
    s8 state;                 /* 0x008: 0 all windows, 1 to the choice of a line, 2 the choice, 3 back; the map alone:
                                 0 fades in, 5 stands, 10 fades out */
    u8 pad9;
    s16 timer;                /* 0x00A: frames in that state */
    void* arch;               /* 0x00C: the pictures, window/jyokyo/jyokyo.cms */
    JyokyoSide side[4];       /* 0x010 */
    JyokyoLine* cur;          /* 0x320: the chosen line */
    int moveTime;             /* 0x324: frames left of the cursor's move */
    s16 x;                    /* 0x328, 0x32A: the cursor as drawn */
    s16 y;
    s16 fromX;                /* 0x32C, 0x32E: start and 0x330, 0x332: end of the move */
    s16 fromY;
    s16 toX;
    s16 toY;
    u32* model;               /* 0x334: model of the chosen line's leader (fn_80006E1C) */
    u8 alpha;                 /* 0x338: of everything */
    u8 infoAlpha;             /* 0x339: of the windows that come with the choice of a line */
    u8 pad33A[6];
    s16 blink;                /* 0x340: alpha of the marks */
    u8 pad342[2];
    f32 scale;                /* 0x344: size of a square of the small map */
    int order[4];             /* 0x348: the sides from top to bottom */
    u16 mapWidth;             /* 0x358 */
    u8 pad35A[2];
} Jyokyo;

typedef struct JyokyoProc {
    u8 proc[0x30];
    Jyokyo* d; /* 0x30 */
} JyokyoProc;

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern JyokyoProc* lbl_804CB960;
extern Jyokyo* lbl_804CB964;
#else
JyokyoProc* lbl_804CB960; /* the process */
Jyokyo* lbl_804CB964;     /* its data */
#endif

/* scripts of the processes, defined in fn_801A4068.cpp */
extern void* lbl_80388DF8[]; /* E_Jyokyo */
extern void* lbl_80388E94[]; /* E_JyokyoMap */
extern void* lbl_80388ED0[]; /* E_JyokyoMapCapture */

/* the functions that the scripts call */
extern void fn_801A4068(void);
extern void fn_801A4614(void);
extern void fn_801A6F54(void);
extern void fn_801A7150(void);
extern void fn_801A77A0(JyokyoProc* p);
extern void fn_801A7840(void);
extern void fn_801A790C(void);
extern void fn_801A7A80(JyokyoProc* p);
extern void fn_801A7ADC(void);
}

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void JyokyoStrings(const char** p) {
    p[0] = "%7d";
    p[1] = "%s%s %s%s";
    p[2] = "MD_TOMAP";
    p[3] = "MD_LEADER";
    p[4] = "MD_CUR";
    p[5] = "MD_RTN";
    p[6] = "E_TutEvent";
    p[7] = "MCTTUT00_0";
    p[8] = "MCTTUT00_1";
    p[9] = "MCTTUT00_2";
    p[10] = "%3d";
    p[11] = "%02d";
    p[12] = ":";
    p[13] = "%s";
    p[14] = "MP_LV";
    p[15] = "%2d";
    p[16] = "MP_HP";
    p[17] = "/%3d";
    p[18] = "EID_POINT_APP";
    p[19] = "window/jyokyo/jyokyo";
    p[20] = ".cms";
    p[21] = "SFX_SYS_STATE_WINDOW_OPEN1";
    p[22] = "SFX_SYS_STATE_WINDOW_MOVE1";
    p[23] = "SFX_SYS_STATE_WINDOW_SELECT1";
    p[24] = "SFX_SYS_CANCEL1";
    p[25] = "";
    p[26] = "E_JyokyoMap";
}
#pragma pop
#endif

#endif
