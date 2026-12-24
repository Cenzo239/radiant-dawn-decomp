#ifndef RJ_800799AC_PROC_BSS_H
#define RJ_800799AC_PROC_BSS_H

#include "game/rJ_800799AC/proc.h"
#include "game/rJ_800799AC/lock.h"

/* The variables of the process system (0x80080F18..0x800894B0), defined once so that a merged source has one copy, in
 * address order: .bss 0x803D9A58-0x803E4EC8, .sbss 0x804CB5C8. fn_80080F18 sets them up, except for the lock: the
 * static initialiser fn_80089494 constructs it. sProcLock is the lock as an object with virtual functions (lock.h). */

/* A command of the process scripts: returns 0 to leave the script until the next frame */
typedef int (*ProcCmd)(Proc*);

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Proc lbl_803D9A58[0x100];
extern Proc* lbl_803E4A58[0x101];
extern Proc* lbl_803E4E60[10];
extern LockRaw lbl_803E4E88;
extern ProcCmd* lbl_803E4EA8[8];
extern Proc** lbl_804CB5C8;
#else
Proc lbl_803D9A58[0x100];   /* the processes */
Proc* lbl_803E4A58[0x101];  /* stack of the free ones, ends with a null pointer */
Proc* lbl_803E4E60[10];     /* roots of the ten trees: the process created last */
LockRaw lbl_803E4E88;       /* held while the stack or the trees change and during searches */
ProcCmd* lbl_803E4EA8[8];   /* tables of commands, by bits 8-10 of the command word; set with fn_80089388 */
Proc** lbl_804CB5C8;        /* top of the stack of the free processes */
#endif
}

#define sProcLock (*(Lock*)&lbl_803E4E88)

#endif
