#ifndef RN_8025EEF0_DIVFORCE_H
#define RN_8025EEF0_DIVFORCE_H
#include "game/rN_8025EEF0/types.h"

/* Army split screen (process "DivForceProc", 0x8026700C..0x8026A334): the slot type and the variables of the original
   file. Only files of the link unit 0x8026700C..0x8026A2E0 may include this header, because it defines the variables.
   The initialised data of the file stands in fn_8026700C.cpp. */

/* A unit in one of the three armies; an army is 5 rows of 4 slots. */
struct Slot {
    void* unit;
    s16 a;          /* offset of the icon, x and y */
    s16 b;
    void clear();   /* fn_802678AC */
    Slot& operator=(const Slot& o) { unit = o.unit; a = o.a; b = o.b; return *this; }
};

/* Definition of a menu: its items (null-terminated), then the virtual table */
struct MenuDef {
    void* items;
    const void* vt;
    u8 pad8[8];
};

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern MenuDef lbl_80430730;
extern Slot lbl_80430740[3][20];
extern s8 lbl_804CC020;
extern const void* lbl_804CC024;
extern s8 lbl_804CC028;
extern const void* lbl_804CC02C;
extern s8 lbl_804CC030;
extern s8 lbl_804CC031;
#else
/* .bss 0x80430730..0x80430920 */
MenuDef lbl_80430730;       /* the yes/no menu before the end of the screen, a static of fn_802680FC */
Slot lbl_80430740[3][20];   /* the slots of the three armies */
/* .sbss 0x804CC020..0x804CC038 */
s8 lbl_804CC020;            /* lbl_804CC024 is constructed */
const void* lbl_804CC024;   /* menu item "yes", a static of fn_802680FC: only a virtual table pointer */
s8 lbl_804CC028;            /* lbl_804CC02C is constructed */
const void* lbl_804CC02C;   /* menu item "no", the same */
s8 lbl_804CC030;            /* lbl_80430730 is constructed */
s8 lbl_804CC031;            /* more than 0 while the unit info or the unit list covers the screen */
#endif
}

#endif
