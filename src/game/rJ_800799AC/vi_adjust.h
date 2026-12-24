#ifndef RJ_800799AC_VI_ADJUST_H
#define RJ_800799AC_VI_ADJUST_H

#include "game/rJ_800799AC/types.h"

/* video.cpp: the process of the menu that adjusts the position and the sharpness of the picture (script lbl_80381330 in
 * fn_8008D058.cpp). Each file derives a struct with what only it needs: the methods in fn_8008C300.cpp, the six sprites
 * behind the arrows in fn_8008CF20.cpp and fn_8008D058.cpp. Names guessed. */
struct AdjProc {
    u8 pad[0x30];   /* Proc */
    void* img;      /* 0x30 the picture behind the menu (lbl_80381300) */
    u8 dirty;       /* 0x34 a setting changed: they are applied before the next drawing */
    void* arrow[3]; /* 0x38 one per setting */
};

#endif
