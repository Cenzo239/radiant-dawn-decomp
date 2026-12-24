#include "revolution/os.h"

// FE10 also links OSGetSaveRegion (0x8031E070, called by __OSBootDolSimple in OSExec.c); the
// setter is not in main.dol. Interface as in the Dolphin SDK's OSReboot.h
// (lib/xd/libs/dolphin/include/dolphin/os/OSReboot.h); body written from that interface.
// (declared in this order: MWCC lays these two out last-declared first, and main.dol has
// SaveStart at 0x804CC6D8, SaveEnd at 0x804CC6DC)
static void* SaveEnd;
static void* SaveStart;

// FE10 (Nov 2006 SDK): no partition type hand-over yet (0x8031E010)
void __OSReboot(u32 resetCode, u32 bootDol) {
    char* argvToPass;
    OSDisableInterrupts();
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);
    argvToPass = NULL;
    __OSBootDol(bootDol, resetCode | 0x80000000, &argvToPass);
}

void OSGetSaveRegion(void** start, void** end) {
    *start = SaveStart;
    *end = SaveEnd;
}
