/* File menu window (FMWin) and its init, an inline function of the original TU: the message table
   and its strings are created with it, ahead of the strings of fn_8019A82C, so it sits in a header
   (which the merged TU reads first). fn_8019F108 is the out-of-line copy. */
#ifndef FM_WIN_H
#define FM_WIN_H
#include "game/rF_8017F400/types.h"

/* file menu window (0x28 bytes, see fn_801958C0.cpp WinAnim) */
typedef struct FMWin {
    s16 flags; /* 0x0 */
    s16 id;    /* 0x2 */
    s16 x4;    /* 0x4 */
    s16 x;     /* 0x6 */
    s16 y;     /* 0x8 */
    s16 fromX; /* 0xa */
    s16 toX;   /* 0xc */
    s16 fromY; /* 0xe */
    s16 toY;   /* 0x10 */
    s16 mode;  /* 0x12 */
    s16 t;     /* 0x14 */
    s16 dur;   /* 0x16 */
    s16 a0;    /* 0x18 */
    s16 a1;    /* 0x1a */
    s16 a2;    /* 0x1c */
    s16 at;    /* 0x1e */
    s16 adur;  /* 0x20 */
    u8 pad22[2];
    char* msg; /* 0x24 */
} FMWin;

extern "C" {
extern void* memset(void* p, int c, u32 n);
extern char* fn_800D0864(const char* id);
/* "FM_LOAD" and "FM_COPY" (8 bytes) are .sdata2, defined at their place in fn_801945C0.cpp */
extern const char lbl_804CE8D0[8], lbl_804CE8D8[8];
}

#pragma push
#pragma readonly_strings on /* the other strings are .rodata (0x8036C488..0x8036C52C) */
static inline void FMWin_Init(FMWin* w, int x4, int id)
{
    const char* tbl[] = {
        "FM_START", lbl_804CE8D0, "FM_CONTINUE", lbl_804CE8D8, "FM_DELETE", "FM_EXTRA", "FM_ILLUST",
        "FM_SOUNDROOM", "FM_MOVIEROOM", "FM_CONVERSATIONROOM", "FM_CONVERSATIONROOM_FE8",
        "FM_RECORDROOM", "FM_EXTRAMAP",
    };
    memset(w, 0, 0x28);
    w->mode = 0;
    w->flags = 1;
    w->x4 = x4;
    w->id = id;
    w->mode = 0;
    w->msg = fn_800D0864(tbl[w->id]);
    w->a0 = 0xFF;
}
#pragma pop

#endif
