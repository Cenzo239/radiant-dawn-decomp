/* Lock::lock, an inline virtual function of the lock class */
#include "game/rJ_800799AC/lock.h"

void fn_8031DD44(void* mutex); /* OSLockMutex */

void fn_80077340(LockRaw* l) {
    fn_8031DD44(l->mutex);
}
