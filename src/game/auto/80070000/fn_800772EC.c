/* Static initialiser of the name table (fn_80076D48.cpp): constructs its lock */
#include "game/rJ_800799AC/lock.h"

extern LockRaw lbl_803CD828;
/* OSInitMutex. It takes one argument; with the class table as a second one the address gets the original's register. */
void fn_8031DD0C(void* mutex, LockVt* vt);

void fn_800772EC(void) {
    lbl_803CD828.vt = &lbl_80380888;
    fn_8031DD0C(lbl_803CD828.mutex, &lbl_80380888);
}
