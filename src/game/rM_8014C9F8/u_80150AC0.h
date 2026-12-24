/* Talk window (unit 80150AC0-80152274): what the per-function files of the unit share.
 *
 * Its process scripts, lbl_80386DF0..lbl_80386E8C, stand in front of the first function that starts them. Command words
 * (guessed; run by rJ_800799AC/fn_8008580C.cpp): 0x2003 name, 0x2004 end callback, 0x200F call, 0x201A call every frame
 * until fn_80083B78, 0x1001 label, 0x100A sleep (frames), 0x100B stay, 0 end; the upper half of a word is its argument. */
#ifndef U_80150AC0_H
#define U_80150AC0_H

#include "game/rM_8014C9F8/win.h"

/* Process that lets the text appear texel by texel through a mask texture: 8 random texels a frame. */
struct Dissolve : Proc {
    u8* tex;    /* 0x30: 32 x 16 mask, one byte a texel (0xFF: the text shows) */
    s16* order; /* 0x34: its 0x200 texels in random order */
    int left;   /* 0x38: frames left */
    int pos;    /* 0x3C: next entry of order */
};

extern "C" {
extern Dissolve* lbl_804CB8A8; /* the running one or NULL; fn_80150CC4 draws the text with its mask */
}

static inline void WinClear(Win* w) {
    int i;
    for (i = 0; i < w->rows; i++) {
        if (w->lines[i] != NULL) {
            w->lines[i]->clear();
        }
    }
    w->head = 0;
    w->tail = 0;
    w->reveal = 0;
}

static inline void WinNext(Win* w) {
    TLine* l = w->lines[w->head % w->rows];
    l->clear();
    w->head++;
    w->reveal = 0;
}

#endif
