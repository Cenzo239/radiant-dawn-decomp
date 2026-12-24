#ifndef RJ_800799AC_VIDEO_H
#define RJ_800799AC_VIDEO_H

#include "game/rJ_800799AC/types.h"

/* The variables of video.cpp (0x8008BD9C..0x8008D750), defined once so that a merged source has one copy, in address
 * order: .bss 0x803E4EC8, .sdata 0x804CA3D0-0x804CA3D8, .sbss 0x804CB5F0-0x804CB608. Names guessed.
 *
 * lbl_804CB5F4, the display flags: 0x1 one frame lasts two retraces, 0x2 leave out the drawing of a frame, 0x4 the
 * frame took longer than a retrace, 0x8 do not look whether it did (main loop, fn_802355D4), 0x40 progressive scan,
 * 0x100 60 Hz mode of a PAL console, 0x10000 NTSC, 0x20000 PAL, 0x40000 PAL with 60 Hz, 0x80000 M-PAL, 0x1000000 the
 * alarm runs. */

typedef struct OSAlarm OSAlarm;
struct OSAlarm {
    void (*handler)(OSAlarm* alarm, void* context); /* 0x00 */
    u32 tag;                                        /* 0x04 */
    s64 end;                                        /* 0x08 */
    OSAlarm* prev;                                  /* 0x10 */
    OSAlarm* next;                                  /* 0x14 */
    s64 period;                                     /* 0x18 */
    s64 start;                                      /* 0x20 */
    void* userData;                                 /* 0x28 */
};

typedef struct GXRenderModeObj {
    u32 viTVmode;             /* 0x00 */
    u16 fbWidth;              /* 0x04 */
    u16 efbHeight;            /* 0x06 */
    u16 xfbHeight;            /* 0x08 */
    u16 viXOrigin;            /* 0x0A */
    u16 viYOrigin;            /* 0x0C */
    u16 viWidth;              /* 0x0E */
    u16 viHeight;             /* 0x10 */
    u32 xFBmode;              /* 0x14 */
    u8 field_rendering;       /* 0x18 */
    u8 aa;                    /* 0x19 */
    u8 sample_pattern[12][2]; /* 0x1A */
    u8 vfilter[7];            /* 0x32 */
} GXRenderModeObj;

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern OSAlarm lbl_803E4EC8;
extern s16 lbl_804CA3D0;
extern s16 lbl_804CA3D2;
extern s8 lbl_804CA3D4;
extern u32 lbl_804CB5F0;
extern volatile u32 lbl_804CB5F4;
extern GXRenderModeObj* lbl_804CB5F8;
extern GXRenderModeObj* lbl_804CB5FC;
extern s8 lbl_804CB600;
extern s8 lbl_804CB601;
#else
OSAlarm lbl_803E4EC8; /* set when progressive scan is switched on; fn_8008BD9C waits for its end */

s16 lbl_804CA3D0 = -1;  /* origin of the picture in the render mode, without the player's offset; -1: not read yet */
s16 lbl_804CA3D2 = -1;
s8 lbl_804CA3D4 = 0x40; /* sum of the weights of the vertical filter, the sharpness: 14 to 114 */

u32 lbl_804CB5F0;              /* retrace count at the start of the frame (fn_8023550C, fn_802355D4) */
volatile u32 lbl_804CB5F4;     /* display flags, see above */
GXRenderModeObj* lbl_804CB5F8; /* interlaced mode of the console */
GXRenderModeObj* lbl_804CB5FC; /* its progressive or 60 Hz mode */
s8 lbl_804CB600;               /* the player's offset of the picture: x, -20 to 20 */
s8 lbl_804CB601;               /* y, -15 to 15 */
#endif
#ifdef __cplusplus
}
#endif

#endif
