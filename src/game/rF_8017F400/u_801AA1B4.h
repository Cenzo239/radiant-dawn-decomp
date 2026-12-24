/* The movie room of the extras ("E_MovieRoom", 0x801AA1B4..0x801AB674): the types, the variables (.sbss 0x804CB988,
 * 0x804CB98C) and the string pool (.rodata 0x8036D4B8) that the per-function files of this original file share. It
 * defines data, so only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RF_8017F400_U_801AA1B4_H
#define RF_8017F400_U_801AA1B4_H
#include "game/rF_8017F400/types.h"

/* A movie of the list */
typedef struct MovieEntry {
    const char* file;  /* 0x0 */
    const char* title; /* 0x4: message id of its name */
    u8 pic;            /* 0x8: its picture: a tile of window/movieroom/movieroom.cms */
} MovieEntry;

/* The scroll bar (made by fn_80179660) */
class MovieBar {
public:
    u8 pad[0x28];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void destroy(int del); /* vtable +0x14 */
};

/* Place of an entry of the list while the list is at its top */
typedef struct MoviePos {
    s16 x;
    s16 y;
    s16 pad4;
} MoviePos;

/* The room's data, 0xD4 bytes: made by fn_801AB618, which keeps it at +0x30 of the process too */
typedef struct MovieRoom {
    u32 flags;        /* 0x00: 1 a movie is on the screen: the room is not drawn */
    int sel;          /* 0x04: the chosen entry */
    s16 listX;        /* 0x08, 0x0A: the window of the list */
    s16 listY;
    s16 x;            /* 0x0C, 0x0E: the cursor as drawn */
    s16 y;
    s16 moveTime;     /* 0x10: frames left of its move (of 4) */
    s16 fromX;        /* 0x12, 0x14: start and 0x16, 0x18: end of the move */
    s16 fromY;
    s16 toX;
    s16 toY;
    u8 pad1A[2];
    f32 scroll;       /* 0x1C: the first row as drawn */
    s16 scrollFrom;   /* 0x20: start and 0x22: end of the scroll move */
    s16 scrollTo;
    s16 scrollTime;   /* 0x24: frames left of it, 0x26: its length */
    s16 scrollLength;
    u8 pad28[2];
    MoviePos pos[11]; /* 0x2A */
    void* arch;       /* 0x6C: the room's pictures, window/movieroom/movieroom.cms */
    char help[0x60];  /* 0x70: the line of key help */
    MovieBar* bar;    /* 0xD0 */
} MovieRoom;

typedef struct MovieProc {
    u8 proc[0x30];
    MovieRoom* room; /* 0x30 */
} MovieProc;

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern MovieProc* lbl_804CB988;
extern MovieRoom* lbl_804CB98C;
#else
MovieProc* lbl_804CB988; /* the process */
MovieRoom* lbl_804CB98C; /* its data */
#endif

extern MovieEntry lbl_80389010[]; /* the movies, defined in fn_801AA1CC.cpp */
}

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void MovieRoomStrings(const char** p) {
    p[0] = "MMR_NAVI_SELECT";
    p[1] = "%s%s %s%s %s%s";
    p[2] = "MMR_SELECT";
    p[3] = "MMR_END";
    p[4] = "MMR_PLAY";
    p[5] = "window/movieroom/movieroom";
    p[6] = ".cms";
    p[7] = "SFX_SYS_SELECT1";
    p[8] = "SFX_SYS_CANCEL1";
    p[9] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[10] = "";
}
#pragma pop
#endif

#endif
