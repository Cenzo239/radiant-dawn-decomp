/* Lock::unlock, an inline virtual function of the lock class */
#include "game/rJ_800799AC/lock.h"

void fn_8031DE20(void* mutex); /* OSUnlockMutex */

void fn_80077308(LockRaw* l) {
    fn_8031DE20(l->mutex);
}
