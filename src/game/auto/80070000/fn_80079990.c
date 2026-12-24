/* Static initialiser of the heaps: constructs their lock */
#include "game/rJ_800799AC/heap.h"

/* OSInitMutex. It takes one argument; with the class table as a second one the address gets the original's register. */
void fn_8031DD0C(void* mutex, LockVt* vt);

void fn_80079990(void) {
    lbl_803CD8A8.vt = &lbl_80380888;
    fn_8031DD0C(lbl_803CD8A8.mutex, &lbl_80380888);
}
