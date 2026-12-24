#ifndef RE_800E5DE4_ONBTWIN_H
#define RE_800E5DE4_ONBTWIN_H

#include "game/rE_800E5DE4/types.h"

/* What is drawn over the units during a battle on the map, with the images of window/onbtlwin.cms: the icons for no
 * damage, a miss and the number of HP lost or gained, and the HP gauge windows. One original file
 * (0x800EDB98..0x800F002C): fn_800EDB98.c, fn_800EE324.cpp, fn_800EF25C.cpp, fn_800EE910.cpp, fn_800EEB3C.cpp,
 * fn_800EEEC4.cpp, fn_800EF0D8.cpp, fn_800EF6F0.c, fn_800EF6F4.cpp and auto/800E0000/fn_800EFEB8.c. */
#ifdef __cplusplus
extern "C" {
#endif

/* E_NoDamageIcon, E_MissIcon, E_DamageIcon */
typedef struct OnBtIcon {
    u8 pad0[0x30];
    void* cms;    /* 0x30: window/onbtlwin.cms */
    Vec pos;      /* 0x34: place on the map */
    u8 pad40[8];
    f32 ofs;      /* 0x48: offset on the screen: down, or to the right (E_MissIcon) */
    s32 timer;    /* 0x4C: frames of the present step */
    s32 alpha;    /* 0x50 */
    s32 z;        /* 0x54: depth; a new icon lies in front of those that are there */
    s32 n;        /* 0x58: E_DamageIcon: change of the HP */
    u8 pad5C[4];
    u8 b60;       /* 0x60 */
} OnBtIcon;

/* E_OnBtWinProc: the gauge window of one unit */
typedef struct OnBtWin {
    u8 pad0[0x30];
    f32 x;        /* 0x30 */
    f32 y;        /* 0x34 */
    Handle* h;    /* 0x38: the unit */
    void* cms;    /* 0x3C */
    u8 alpha;     /* 0x40 */
    u8 t;         /* 0x41: shake: frames done */
    u8 dur;       /* 0x42: shake: frames in all, 0 = none */
    u8 amp;       /* 0x43: shake: size */
    u8 side;      /* 0x44: shake: 0 = the whole window, 1 = the HP number */
    u8 t2;        /* 0x45: glow of the frame: frames done */
    u8 dur2;      /* 0x46: glow of the frame: frames in all, 0 = none */
    u8 wide;      /* 0x47: the wide frame */
} OnBtWin;

/* E_OnBtWindow: owns the gauge windows of up to two units and fades them in and out */
typedef struct OnBtWindow {
    u8 pad0[0x30];
    u8 mode;      /* 0x30: where the windows stand: 0 = under the units, 1..3 = fixed heights */
    u8 timer;     /* 0x31 */
    u8 pad32[2];
    int x[2];     /* 0x34 */
    int y;        /* 0x3C */
    void* cms;    /* 0x40 */
    OnBtWin* win[2]; /* 0x44 */
    Handle* h[2];    /* 0x4C */
} OnBtWindow;

/* E_OnBtVary: runs the HP a unit shows from one value to another */
typedef struct OnBtVary {
    u8 pad0[0x30];
    Handle* h;    /* 0x30 */
    s32 t;        /* 0x34: frames done */
    s32 n;        /* 0x38: frames in all */
    u8 pad3C[4];
    f32 from;     /* 0x40 */
    f32 to;       /* 0x44 */
} OnBtVary;

/* Process scripts, each defined before the function that starts it (command words: see fn_800EB410.cpp). They are the
 * .data of the original file, 0x80384E00..0x80384F40. */
extern void* lbl_80384E00[17]; /* E_NoDamageIcon, fn_800EDB98.c */
extern void* lbl_80384E44[17]; /* E_MissIcon, fn_800EDB98.c */
extern void* lbl_80384E88[17]; /* E_DamageIcon, fn_800EDB98.c */
extern void* lbl_80384ED0[6];  /* E_OnBtWinProc, fn_800EF6F4.cpp */
extern void* lbl_80384EE8[12]; /* E_OnBtWindow, fn_800EF6F0.c */
extern void* lbl_80384F18[9];  /* E_OnBtVary, auto/800E0000/fn_800EFEB8.c */

/* Functions of the file that its other parts use */
extern void fn_800EE324(OnBtIcon*);
extern void fn_800EE77C(void);
extern void fn_800EE78C(void);
extern void fn_800EF25C(void*);
extern void fn_800EF6F0(void*);
extern void fn_800EF6F4(OnBtWindow*, Handle*, Handle*, int);
extern void fn_800EFD74(OnBtVary*);
extern int fn_800EFE88(OnBtVary*, Handle*);

/* Processes and files */
extern void* fn_80081050(void* script, void* parent);
extern void fn_80081A90(void*);
extern void fn_80083B78(void*);
extern void* fn_80083B84(void* script);
extern void fn_80083DC4(void*, int);
extern void fn_800893E4(void* script, int (*)(OnBtIcon*, s32*), s32*);
extern void* fn_8001D3B4(const char*);
extern void fn_8001D424(void*);
extern void fn_8023F1A0(const char*, int);
extern f32 fn_8001EF30(f32, f32, f32, f32);
extern void fn_800D5AF0(Handle*);

#ifdef __cplusplus
}
#endif

#endif
