#include "game/rL_80133EB4/types.h"

/* The map grid; only its size is used here. */
struct MapSize { s32 w, h; u8 pad[0x15867 - 8]; };

extern "C" {
extern u8 lbl_804CB84C;                /* wrapped scrolling on */
extern s8 lbl_804CB84D, lbl_804CB84E;  /* map origin x, y */
extern s8 lbl_804CB84F, lbl_804CB850;  /* step x, y */
extern u8 lbl_804CB852;                /* frame counter of the step, read by fn_8013531C */
extern MapSize lbl_803EC898;

/* Moves the wrapped map origin back by one step and restarts the scroll. */
void fn_8013E77C(void) {
    if (lbl_804CB84C) {
        u8 w = lbl_803EC898.w;
        u8 h = lbl_803EC898.h;
        lbl_804CB84D = (lbl_804CB84D + w - lbl_804CB84F) % w;
        lbl_804CB84E = (lbl_804CB84E + h - lbl_804CB850) % h;
        lbl_804CB852 = 1;
    }
}
}
