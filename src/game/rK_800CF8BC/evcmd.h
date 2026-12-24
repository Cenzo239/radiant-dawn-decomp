#ifndef RK_800CF8BC_EVCMD_H
#define RK_800CF8BC_EVCMD_H

#include "game/rK_800CF8BC/types.h"

/* Data of the event script commands (one original file, 0x800D7778-0x800E1DEC): the scripts of the processes the
 * commands start, in address order, and the saved map camera.
 *
 * A process script is a run of command words, some followed by an operand. A word holds the opcode in bits 0-11, the
 * length in words in bits 12-15 and an argument in the upper half (format: rJ_800799AC/NOTES.md). Used here:
 *   0x2003 name of the process         0x200F call
 *   0x2004 callback at its end         0x2014 wait while the call returns nonzero
 *   0x2005 callback of every frame     0x201A call every frame until fn_80083B78 stops it
 *   0x1007 end if already running      0x100A sleep (argument: frames, 0 is until the next one)
 *   0x1104 wait for the screen fade    0x100B stay
 *   0      end
 * They are defined in fn_800D7D74.cpp and fn_800DC770.cpp, each before the first function that uses it. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80384018[], lbl_80384030[], lbl_80384110[], lbl_80384138[], lbl_80384158[], lbl_80384170[];
extern u8 lbl_80384188[], lbl_803841AC[], lbl_803841C8[], lbl_803841E8[], lbl_80384200[];
#else
extern void* lbl_80384018[6];  /* E_EventState: the options the running event has changed */
extern void* lbl_80384030[9];  /* E_MuEventInst: parent of the unit actions the event has started */
extern void* lbl_80384110[10]; /* E_FileCamera: camera animation read from a file */
extern void* lbl_80384138[7];  /* E_EventCursor: map cursor */
extern void* lbl_80384158[6];  /* E_EventEffect: effect waiting for its file */
extern void* lbl_80384170[6];  /* E_HidePrim2D */
extern void* lbl_80384188[9];  /* PointProc: highlighted tile */
extern void* lbl_803841AC[7];  /* E_MapHide */
extern void* lbl_803841C8[7];  /* E_MapShow */
extern void* lbl_803841E8[6];  /* E_UnitRescuePost */
extern void* lbl_80384200[6];  /* E_UnitSendPost */
#endif

/* The map camera as CopyMapCamera (fn_800DC770) saves it for PastMapCamera (fn_800DC824) and InstantPastMapCamera
 * (fn_800DC9D4). */
struct SavedCam {
    u8 valid; /* 0x00: a camera is saved; cleared by the static initialiser fn_800E1DDC */
    u8 pad1[3];
    f32 x4; /* 0x04: +4, +8 and +0xC of the camera (two angles and the distance, guessed) */
    f32 x8;
    f32 xC;
    Vec v;  /* 0x10: the point it looks at */
    s16 tx; /* 0x1C: position of the map cursor */
    s16 ty; /* 0x1E */
};
extern SavedCam lbl_803E8F78;

#endif
