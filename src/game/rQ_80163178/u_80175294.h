/* The logos at the start of the game, process "E_OpeningLogo" (0x80175294..0x80175E5C, one whole original file): the
 * object of the process, which fn_80175294.cpp (the steps, the data) and fn_80175444.cpp (the drawing) share. Names are
 * guesses. */
#ifndef RQ_U_80175294_H
#define RQ_U_80175294_H
#include "game/rQ_80163178/base.h"

struct LogoProc : Proc {
    void* pic;     /* 0x30: the file with the pictures, one of lbl_803878F0 */
    u32 page;      /* 0x34: the picture on the screen */
    u32 nextPage;  /* 0x38: the picture that it changes to; the same one while there is no change */
    u32 time;      /* 0x3C: frames since the start of this part of the logos */
    u32 pageTime;  /* 0x40: frames since the last change of picture */
    u32 fadeLen;   /* 0x44: frames that a change takes */
    u32 fadeLeft;  /* 0x48: frames that are left of it */
};

#endif
