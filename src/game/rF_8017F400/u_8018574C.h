/* The moving background of the menus (processes "E_BackDraw" and "E_BackLetter", 0x8018574C..0x80185C8C): the types and
 * the inline function that opens its pictures. The scripts are defined in fn_8018587C.cpp. Names are guesses. */
#ifndef U_8018574C_H
#define U_8018574C_H
#include "game/rF_8017F400/types.h"

/* E_BackDraw: the background, scrolling down */
typedef struct BackDraw {
    u8 proc[0x30];
    void* arch; /* 0x30: the pictures: tile 0 the background, 1 what lies over it, 2..9 the letters */
    int scroll; /* 0x34: 0..0x3FF */
} BackDraw;

/* E_BackLetter: one of the letters that float over it and glow */
typedef struct BackLetter {
    u8 proc[0x30];
    BackDraw* back; /* 0x30 */
    f32 x;          /* 0x34 */
    f32 y;          /* 0x38: of 0x200, it moves with half the speed of the background */
    f32 period;     /* 0x3C: seconds from one glow to the next */
    f32 time;       /* 0x40 */
    int tile;       /* 0x44 */
} BackLetter;

extern "C" {
extern void fn_800068A0(void*, const char*);

/* The class's inline comes before every function of the original file: MWCC makes the name table lbl_804CE708 where the
 * inline is defined, so it is the first item of the .sdata2 pool, ahead of fn_8018574C's literals. */
#pragma push
#pragma readonly_strings on /* lbl_8036BC48, lbl_8036BC58 are .rodata */
static inline void BackOpen(void** arch, int mode) {
    const char* names[2] = { "window/back.cms", "window/back2.cms" };
    fn_800068A0(arch, names[mode]);
}
#pragma pop
}
#endif
