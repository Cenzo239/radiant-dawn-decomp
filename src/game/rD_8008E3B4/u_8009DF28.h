#ifndef RD_U_8009DF28_H
#define RD_U_8009DF28_H

/* What the files of the original file 0x8009DF28-0x800A2200 share: its strings, its variables and its scripts. The file
 * runs the events of a chapter: for each kind of event entry (docs/formats/maps_events.md, "Trigger kinds") it has a
 * test and a function that starts the process E_EventCaller on the entries that pass it.
 * C and C++ files include this header, after the one with the integer types. It defines data: only files whose functions
 * are all in this link unit may include it. */

/* The strings of the functions are one read-only object (lbl_80364B30, 0x68 bytes). The functions write them as
 * literals, so that the pool belongs to the source like in the original. */
#pragma pool_strings on
#pragma readonly_strings on

#ifdef __cplusplus
extern "C" {
#endif

/* What the tests compare an event entry with. The functions that look for an event fill it in; the meaning of the
 * fields depends on the kind of the entry. */
typedef struct EvFilter {
    s16 a;  /* 0x0 kind 5: x of the tile, -1 any; kinds 0xD and 0x13: compared with the entry's 0x18 and 0x16 */
    s16 b;  /* 0x2 kind 5: y of the tile, -1 any; kind 0x13: compared with the entry's 0x18 */
    s16 c;  /* 0x4 kind 5: command of the tile (visit, seize, ...), 0 any */
    s16 d;  /* 0x6 kinds 0xD and 0x14: number of the person */
    s16 d2; /* 0x8 kind 0xD: number of the other person */
    u8 e;   /* 0xA 1: nothing is started, only the answer counts; the script command Check returns it */
} EvFilter;

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern EvFilter lbl_803E50B0;
extern u32 lbl_804CB620;
extern u32 lbl_804CB624;
extern u8 lbl_80381B58[];
extern u8 lbl_80381B80[];
extern u8 lbl_80381BD4[];
#else
/* .bss 0x803E50B0-0x803E50C0; other units use it too */
EvFilter lbl_803E50B0;

/* .sbss 0x804CB620-0x804CB628: the next command of two processes of the battle map when the script command SuspendEvent
 * ran, 0 if there was no such process. ResumeEvent goes on from there. */
u32 lbl_804CB620; /* E_BMapMain (lbl_80379FA8) */
u32 lbl_804CB624; /* E_BMapPlph (lbl_8037DB60) */

/* The scripts of the processes, defined in fn_8009E900.cpp */
extern void* lbl_80381B58[10]; /* E_EventCancelFadeOut: the player skips the event */
extern void* lbl_80381B80[21]; /* E_Event: runs the script function of one event entry */
extern void* lbl_80381BD4[7];  /* E_EventCaller: runs the entries of one kind that pass a test */

/* Scaffolding, not game code (nothing calls it, so the link drops it): the strings in their original order, so that each
 * one has its original offset in every file that includes this header. */
#pragma push
#pragma force_active off
static void EventStrPool(const char** p)
{
    p[0] = "gf_canceled";    /* 0x00 flag: the player skips the event */
    p[1] = "GameController"; /* 0x0C names of processes */
    p[2] = "E_Event";        /* 0x1B */
    p[3] = "gf_gameover";    /* 0x23 */
    p[4] = "G_TRIANGLE_%s";  /* 0x2F flag of a triangle attack */
    p[5] = "gf_complete";    /* 0x3D */
    p[6] = "E_BMapPlph";     /* 0x49 */
    p[7] = "E_CP_PhaseMain"; /* 0x54 */
}
#pragma pop
#endif

#ifdef __cplusplus
}
#endif

#endif
