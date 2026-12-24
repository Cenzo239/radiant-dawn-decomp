/* Static initialiser of the process system (0x80080F18..0x800894B0): constructs its lock, which is defined in
 * game/rJ_800799AC/proc_bss.h. */
#include "game/rJ_800799AC/lock.h"

extern LockRaw lbl_803E4E88;
/* OSInitMutex. It takes one argument; with the class table as a second one the address gets the original's register. */
void fn_8031DD0C(void *mutex, LockVt *vt);

void fn_80089494(void) {
    lbl_803E4E88.vt = &lbl_80380888;
    fn_8031DD0C(lbl_803E4E88.mutex, &lbl_80380888);
}
