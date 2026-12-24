#ifndef RJ_800799AC_MCARD_H
#define RJ_800799AC_MCARD_H

#include "game/rJ_800799AC/proc.h"

/* Reader of the Path of Radiance save on a GameCube memory card (fn_80079BE4..fn_8007A3BC, on the CARD library of the
 * SDK). One object holds everything; two processes work on it (E_MCMount, E_MCRead: fn_800799AC.cpp). */
struct SaveFile {
    u8 buf[0xA000];      /* work area of the CARD library */
    int fd;              /* 0xA000 card channel, always slot A */
    volatile int result; /* 0xA004 last CARD result (0 ready, negative: error); written by the callbacks */
    int size;            /* 0xA008 sector size */
    u8 padA00C[0xC];
    u8 opened;           /* 0xA018 the card is mounted */
    u8 dirOpen;          /* 0xA019 the file is open */
    volatile u8 busy;    /* 0xA01A a card operation is running; cleared by the callbacks */
    u8 padA01B;
    u8 cmdBlock[0x14];   /* 0xA01C CARDFileInfo of the open file */
    u32 tick;            /* 0xA030 start time, then the time it took */
    void* data;          /* 0xA034 the file is read to this buffer */
};

extern "C" { extern SaveFile lbl_803CD8E0; } /* defined in fn_800799AC.cpp */

#endif
