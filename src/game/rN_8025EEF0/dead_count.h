#ifndef RN_8025EEF0_DEAD_COUNT_H
#define RN_8025EEF0_DEAD_COUNT_H
/* The dead count screen (process "E_DeadCount", 0x8027F9B0..0x80280F1C): its state block and the variables of the
 * original file. Only files of the link unit 0x8027F9B0..0x80280E5C may include it, because it defines the variables;
 * the small functions behind the unit reach them by name.
 * C and C++; a C file includes it after a header with the type s16 (m2c_prelude.h). */
#ifdef __cplusplus
#include "game/rN_8025EEF0/types.h"
#endif

/* The state block, 0x24 bytes. */
typedef struct Bars {
    s16 m0;                 /* +0x00 number shown before the last change, -1: none */
    s16 m2;                 /* +0x02 number shown now, -1: none */
    s16 m4, m6;             /* +0x04 position on the screen */
    s16 m8, mA, mC, mE;     /* +0x08 set to the same position at the start */
    s16 m10;
    s16 m12;                /* +0x12 step of the fade in and out, 0..8 */
    s16 m14;                /* +0x14 frame of the pulse */
    s16 m16;                /* +0x16 frames left of the change from m0 to m2 */
    s16 m18;                /* +0x18 opacity of the screen */
    s16 m1A, m1C;           /* +0x1A opacity of the two numbers */
    u8 pad1E[2];
    void* m20;              /* +0x20 window/deadcount.cms */
} Bars;

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Bars* lbl_804CC0A8;
extern u8* lbl_804CC0AC;
#else
Bars* lbl_804CC0A8; /* the state block (fn_80280CB4 allocates it) */
u8* lbl_804CC0AC;   /* the process; its +0x30 holds the block */
#endif
#ifdef __cplusplus
}
#endif

#endif
