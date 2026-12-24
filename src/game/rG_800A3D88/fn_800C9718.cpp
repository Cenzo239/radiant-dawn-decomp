/* The pause process: its script (lbl_803829D8) and the switch that starts and ends it (fn_800C9718). It is the end of
 * the original file of the screen effects, which begins with fn_800C7B74 (see fn_800C9084.cpp for the other scripts). */
#include "game/rG_800A3D88/types.h"

#pragma readonly_strings on /* the name of the process is in .sdata2 */

extern "C" {

/* Freezes the other processes and shows a copy of the last frame, darkened within 6 frames. */
struct PauseP {
    u8 proc[0x28];     /* what every process has */
    s16 wait;          /* 0x28 frames left of the command 0x101B */
    u8 p2a[6];
    u8 state;          /* 0x30 0x7B: end */
    u8 p31[3];
    s16 bright;        /* 0x34 `from` to `to` */
    s16 m36;
    f32 from, to;      /* 0x38 */
    u8 p40[8];
    void* copy;        /* 0x48 the pixels of the frame */
    u8 tex[0x20];      /* 0x4C GXTexObj of `copy` */
};

void fn_800C9280(PauseP*); /* wakes the other processes, frees the copy */
void fn_800C92CC(PauseP*); /* copies the frame */
void fn_800C9230(PauseP*); /* freezes the other processes */
void fn_800C93C0(PauseP*); /* draws the copy, ends the process in state 0x7B */
void fn_800C96A8(PauseP*); /* fades */
PauseP* fn_80083B84(void*); /* the running process of a script, or NULL */
#if TARGET_PC
FE10_PROTO void* fn_80081050(void*, p32arg);
extern u8 lbl_803829D8[]; /* the port takes the data objects from the dtk split */
#else
void* fn_80081050(void*, int);

/* Command words of the interpreter fn_80085F0C, each followed by its argument if it takes one: 0x2003 name,
   0x2004 end callback, 0x200F call, 0x100A next frame, 0x2005 callback of every frame, 0x101B frames the loop below
   lasts, 0x201A loop, 0x100B stay. */
void* lbl_803829D8[18] = {
    (void*)0x2003, (void*)"E_Pause",
    (void*)0x54911001,
    (void*)0x2004, (void*)fn_800C9280,
    (void*)0x200F, (void*)fn_800C92CC,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800C9230,
    (void*)0x100A,
    (void*)0x2005, (void*)fn_800C93C0,
    (void*)0x0006101B,
    (void*)0x201A, (void*)fn_800C96A8,
    (void*)0x100B,
    (void*)0
};
#endif

/* Pause on / off. */
void fn_800C9718() {
    if (fn_80083B84(lbl_803829D8) != NULL) {
        PauseP* p = fn_80083B84(lbl_803829D8);
        p->state = 0x7B;
    } else {
        fn_80081050(lbl_803829D8, 5);
    }
}
}
