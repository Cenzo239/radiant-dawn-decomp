/* The picture room of the extras ("E_IllustRoom", 0x801A2588..0x801A4068): the types, the variables (.sbss 0x804CB948,
 * 0x804CB94C) and the string pool (.rodata 0x8036D10C) that the per-function files of this original file share. It
 * defines data, so only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RF_8017F400_U_801A2588_H
#define RF_8017F400_U_801A2588_H
#include "game/rF_8017F400/types.h"

/* One picture of the list */
typedef struct PicEntry {
    const char* person; /* glossary entry of the person: the picture can be seen once it is known; 0 ends the list */
    const char* file;   /* illust/akatuki/<file>.cms */
} PicEntry;

/* The scroll bar (made by fn_80179660) */
class PicBar {
public:
    u8 pad[0x28];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void destroy(int del); /* vtable +0x14 */
};

/* The room's data, 0x98 bytes: made by fn_801A3F9C, which keeps it at +0x30 of the process too */
typedef struct PicRoom {
    void* arch;       /* 0x00: the window's pictures, window/illustroom/illustroom.cms */
    void* pic;        /* 0x04: the picture on the screen */
    void* oldPic;     /* 0x08: the one before it */
    int show;         /* 0x0C: what is drawn: 1 the cursor, 2 the list, 4 the picture */
    s16 sel;          /* 0x10: the chosen entry */
    s16 x;            /* 0x12, 0x14: the cursor as drawn */
    s16 y;
    s16 moveTime;     /* 0x16: frames left of its move (of 4) */
    s16 fromX;        /* 0x18, 0x1A: start and 0x1C, 0x1E: end of the move */
    s16 fromY;
    s16 toX;
    s16 toY;
    u8 count;         /* 0x20: entries of the list */
    u8 pad21;
    s16 height;       /* 0x22: height of the list's window */
    f32 scroll;       /* 0x24: the first row as drawn */
    s16 scrollFrom;   /* 0x28: start and 0x2A: end of the scroll move */
    s16 scrollTo;
    s16 scrollTime;   /* 0x2C: frames left of it, 0x2E: its length */
    s16 scrollLength;
    PicEntry* list;   /* 0x30 */
    char help[0x60];  /* 0x34: the line of key help */
    PicBar* bar;      /* 0x94 */
} PicRoom;

typedef struct PicProc {
    u8 proc[0x30];
    PicRoom* room; /* 0x30 */
} PicProc;

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern PicProc* lbl_804CB948;
extern PicRoom* lbl_804CB94C;
#else
PicProc* lbl_804CB948; /* the process */
PicRoom* lbl_804CB94C; /* its data */
#endif

/* defined in fn_801A2588.cpp */
extern PicEntry lbl_80388AA0[]; /* the pictures */
extern void* lbl_80388D50[];    /* script of the process */

/* the functions that the script calls */
extern void fn_801A2588(void);
extern void fn_801A2F14(void);
extern void fn_801A3068(void);
extern void fn_801A3104(void);
extern void fn_801A32BC(void);
extern void fn_801A3898(void);
extern void fn_801A39AC(void);
}

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void PicRoomStrings(const char** p) {
    p[0] = "MIR_NAVI_SELECT";
    p[1] = "\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48"; /* six wide question marks */
    p[2] = "window/illustroom/illustroom";
    p[3] = ".cms";
    p[4] = "%s%s %s%s %s%s";
    p[5] = "MIR_SELECT";
    p[6] = "MIR_END";
    p[7] = "MIR_DECIDE";
    p[8] = "SFX_SYS_SELECT1";
    p[9] = "SFX_SYS_CANCEL1";
    p[10] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[11] = "%s%s %s\x81\x5E%s%s"; /* with a wide slash */
    p[12] = "MIR_RETURN";
    p[13] = "illust/akatuki/";
    p[14] = "SFX_SYS_INFO_WINDOW_SELECT1";
    p[15] = "";
}
#pragma pop
#endif

#endif
