#ifndef RJ_800799AC_PRIM2D_H
#define RJ_800799AC_PRIM2D_H

#include "game/rJ_800799AC/types.h"

/* State of the 2D layer (Prim2D.c, 0x8007DF48..0x80080F18). It is the head of one block of memory; the rest of the
 * block is handed out in order to the nodes and the drawing commands of the frame. A node holds a copy of the settings
 * from 0x20 on, so commands with equal settings share one. */
struct Mat8 {
    u32 w[8];
};

struct Col3 {
    u32 w[3];
};

struct GState {
    GState* self;   /* 0x00 */
    u32 size;       /* 0x04 */
    u8 pad08[4];
    u8* list;       /* 0x0C */
    int v10;        /* 0x10 */
    int v14;        /* 0x14 */
    u32 v18;        /* 0x18 */
    u8 pad1C[4];
    u16 flags;      /* 0x20 */
    u8 alpha;       /* 0x22 */
    u8 v23;         /* 0x23 */
    u8 v24;         /* 0x24 */
    u8 pad25[3];
    f32 time;       /* 0x28 */
    int v2C;        /* 0x2C */
    int v30;        /* 0x30 */
    Mat8 mat;       /* 0x34 */
    Col3 color;     /* 0x54 */
    f32 m60[13];    /* 0x60 */
    f32 v94;        /* 0x94 */
    f32 v98;        /* 0x98 */
    f32 v9C;        /* 0x9C */
    f32 vA0;        /* 0xA0 */
    u32 tick;       /* 0xA4 time the last drawing pass took */
    u8 mode;        /* 0xA8 */
    u8 vA9;         /* 0xA9 */
};

extern "C" { extern GState* lbl_804CB5C0; } /* defined in fn_8007DEE4.cpp */

#endif
