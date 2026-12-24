/* Lock::tryLock, an inline virtual function of the lock class */
#include "game/rJ_800799AC/lock.h"

int fn_8031DF54(void* mutex); /* OSTryLockMutex */

int fn_80077310(LockRaw* l) {
    return fn_8031DF54(l->mutex) != 0;
}
