#ifndef RS_8023FD30_SNDVAR_H
#define RS_8023FD30_SNDVAR_H
#include "game/rS_8023FD30/types.h"

/* The sound manager's small variables, defined once for the unit, each run in address order: .sbss lbl_804CBFD8 ..
   lbl_804CBFF8 and .sdata lbl_804CAAC0 .. lbl_804CAACC. No other unit uses them. audio.h and sndmgr.h include this
   header; the big objects (.bss) are in sndmgr.h. */

/* A BitSet<32> (savejob.h; its class table is lbl_80391150) */
struct SndFlagSet {
    const void* vt;
    u32 w[1];
};

/* Gets a sound right before it starts */
struct SndSound;
typedef void (*SndStartCallback)(SndSound*);

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_804CBFD8;
extern void* lbl_804CBFDC;
extern void* lbl_804CBFE0;
extern void* lbl_804CBFE4;
extern SndFlagSet lbl_804CBFE8;
extern u8 lbl_804CBFF0;
extern SndStartCallback lbl_804CBFF4;
extern s32 lbl_804CBFF8;
extern f32 lbl_804CAAC0, lbl_804CAAC4, lbl_804CAAC8, lbl_804CAACC;
#else
void* lbl_804CBFD8;             /* the sound table file, which the sound configurations are in */
void* lbl_804CBFDC;             /* expanded heap for the sounds and for nw4r's buffers */
void* lbl_804CBFE0;             /* work buffer of the reverb effect */
void* lbl_804CBFE4;             /* work buffer of the chorus effect */
SndFlagSet lbl_804CBFE8;        /* bit 0: paused by the HOME Menu (fn_8024DEF0, fn_8024E3AC), bit 1: by the disc
                                   error screen (fn_8024E8D8, fn_8024ED94), bit 2: the update fn_80257CC8 has run
                                   once with bit 1 set and stands still */
u8 lbl_804CBFF0;                /* set before a reset of the console (fn_8024F2F4): sounds no longer start */
SndStartCallback lbl_804CBFF4;  /* set by fn_80257C18 */
s32 lbl_804CBFF8;               /* number of commands in sCmds */

/* The lowest volume of each kind of sound: its two update functions take the larger one of this and the faded
   volume. In the original it is the 0.0f of a call like Max(0.0f, volume), once per kind: MWCC gives a literal
   passed by const reference an object of its own in .sdata, even a zero. Here the two functions of a kind are in
   different files or expansions, so the object has a name; without the pragma a written zero goes to .sbss. */
#pragma push
#pragma explicit_zero_data on
f32 lbl_804CAAC0 = 0.0f;        /* sequences */
f32 lbl_804CAAC4 = 0.0f;        /* streams */
f32 lbl_804CAAC8 = 0.0f;        /* wave sounds */
f32 lbl_804CAACC = 0.0f;        /* 3D sounds */
#pragma pop
#endif
}

#endif
