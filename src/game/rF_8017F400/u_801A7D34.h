/* The level up window ("E_LevelUp") and the class change window ("E_ClsChg"), 0x801A7D34..0x801AA1B4: the types, the
 * positions of the stats and the string pool (.rodata 0x8036D360) that the per-function files of this original file
 * share. It defines data, so only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RF_8017F400_U_801A7D34_H
#define RF_8017F400_U_801A7D34_H
#include "game/rF_8017F400/types.h"

/* The rectangle that fn_801A7D34 gives to GXSetScissor */
struct ClipRect {
    s16 x, y, w, h;
    ClipRect() {}
    ClipRect(s16 ax, s16 ay, s16 aw, s16 ah) { x = ax; y = ay; w = aw; h = ah; }
};

/* The mark of a stat that has grown */
typedef struct StatMark {
    int on;       /* 0x00: 5 from then on */
    u8 pad4[0xC];
    void* arrow;  /* 0x10: the model EID_ARROW2 beside it */
} StatMark;

/* The window's data, 0x14C bytes: made by fn_801AA070, fn_801AA0DC and fn_801AA148, which keep it at +0x30 of the
 * process. The ten stats are the eight of a level up and two more that only a class change shows. */
typedef struct LevelUp {
    int flags;            /* 0x000: 1 a key was pressed, the other stats grow at once; 2 their one sound was played */
    int state;            /* 0x004: of fn_801A7FDC */
    int step;             /* 0x008: how many stats have had their turn */
    int timer;            /* 0x00C: frames in that state */
    int mode;             /* 0x010: 0 level up, 1 class change, 2 class change with SID_HIGHEST (fn_801866B0) */
    u8* unit;             /* 0x014 */
    void* arch;           /* 0x018: the pictures, window/level/level.cms */
    s8 level;             /* 0x01C */
    s8 stat[10];          /* 0x01D: the stats before they grow */
    s8 gain[10];          /* 0x027: what they gain */
    u8 pad31[3];
    f32 scale[10];        /* 0x034: size of the number of a stat that has just grown, from 2 to 1 */
    int levelTime[3];     /* 0x05C: frames left of the three flashes of the new level */
    u8 alpha;             /* 0x068: of everything */
    u8 pad69[3];
    u32 unk6C;            /* 0x06C */
    StatMark mark[10];    /* 0x070 */
    f32 open;             /* 0x138: height of the line with the class and the level: 1 open, 0 shut */
    u8* job;              /* 0x13C: the class; at +0x14 the one that it changes to */
    u8 sound;             /* 0x140: the sound player (fn_8024F3FC) that plays more softly meanwhile */
    u8 pad141[3];
    void* faceName;       /* 0x144: FID_xxx */
    void* face;           /* 0x148: the picture that belongs to it */
} LevelUp;

typedef struct LevelUpProc {
    u8 proc[0x30];
    LevelUp* d; /* 0x30 */
} LevelUpProc;

extern "C" {
/* x and y of the ten stats in the window, defined in fn_801A7FDC.cpp */
extern s16 lbl_80388F00[];
extern s16 lbl_80388F14[];
}

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void LevelUpStrings(const char** p) {
    p[0] = "window/level/level";
    p[1] = ".cms";
    p[2] = "SFX_SYS_CLASS_CHANGE1";
    p[3] = "SFX_SYS_LV_UP1";
    p[4] = "EID_STATUS";
    p[5] = "SFX_SYS_PARAMETER_UP1";
    p[6] = "EID_ARROW2";
    p[7] = "%d";
    p[8] = "EID_LEVELUP";
    p[9] = "SFX_FF_LEVEL_UP1";
    p[10] = "";
}
#pragma pop
#endif

#endif
