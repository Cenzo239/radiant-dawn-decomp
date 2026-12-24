/* The help window ("E_Help", 0x8019FF0C..0x801A2588): the types, the window (.bss 0x8041EB20) and the prototypes that the
 * per-function files of this original file share. It defines data, so only files whose functions are all in this unit
 * include it; the many callers elsewhere (inline helpers that reach the window by name) declare it themselves. Names are
 * guesses. */
#ifndef RF_8017F400_U_8019FF0C_H
#define RF_8017F400_U_8019FF0C_H
#include "game/rF_8017F400/types.h"

extern "C" {

/* The data of an item, as far as the window reads it */
typedef struct HelpItemData {
    const char* id;         /* 0x00: "IID_..." */
    u8 pad4[0x12 - 0x4];
    u8 kind;                /* 0x12: kind of weapon or item */
    u8 pad13[0x18 - 0x13];
    s16 level;              /* 0x18: weapon level it needs, in points (fn_801113DC gives the letter) */
} HelpItemData;

typedef struct HelpItem {
    HelpItemData* d; /* 0x00: 0 for an empty slot */
} HelpItem;

/* The window, 0x124 bytes. Everything that moves is stored three times: as drawn, at the start and at the end of the
   move. */
typedef struct HelpWin {
    u32 flags;          /* 0x000: 1 the window closes, 2 opened by fn_801A23E0 (without the cursor, any key closes it) */
    char line[3][0x40]; /* 0x004: the lines of the text */
    void* res;          /* 0x0C4: its pictures, window/help/help.cms */
    HelpItem* item;     /* 0x0C8: item whose values stand above the text, or 0 */
    int time;           /* 0x0CC: frames left of the move (of 8) */
    int nlines;         /* 0x0D0 */
    int maxw;           /* 0x0D4: width of the longest line */
    s16 kind;           /* 0x0D8: 1: the brown window of fn_801A23E0 */
    f32 x, y;           /* 0x0DC: what the window explains (place of the cursor) */
    f32 fromX, fromY;   /* 0x0E4 */
    f32 toX, toY;       /* 0x0EC */
    f32 winX, winY;     /* 0x0F4: corner of the window */
    f32 winFromX, winFromY; /* 0x0FC */
    f32 winToX, winToY; /* 0x104 */
    f32 w, h;           /* 0x10C: its size */
    f32 fromW, fromH;   /* 0x114 */
    f32 toW, toH;       /* 0x11C */
} HelpWin;

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern HelpWin lbl_8041EB20;
#else
HelpWin lbl_8041EB20;
#endif

/* the process scripts, defined in fn_8019FFE4.cpp */
extern void* lbl_80388A70[]; /* "E_Help": the window */
extern void* lbl_80388A90[]; /* closes the window of fn_801A23E0 on a key press */

extern void fn_8019FF0C(void);                                       /* clips the text to the window */
extern void fn_8019FFD4(void* proc);                                 /* draws the window, every frame */
extern void fn_8019FFE4(HelpWin* e, void* proc);
extern void fn_801A1A80(void);                                       /* end of the process */
extern void fn_801A1CFC(HelpWin* h);                                 /* starts to close the window */
extern void fn_801A1DCC(HelpWin* h, const char* msg, f32 x, f32 y);  /* explains a message id */
extern void fn_801A1F64(HelpWin* h, HelpItem* e, f32 x, f32 y);      /* explains an item */
extern void fn_801A2268(HelpWin* h, const char* s);                  /* splits the text into lines */
extern void fn_801A2384(void* proc);

}

#endif
