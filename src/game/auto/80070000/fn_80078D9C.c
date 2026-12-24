/* Allocate from the heap with the number that fn_8023FBF4 returns: fn_80078D28 inlined, so it takes the lock twice */
#include "game/rJ_800799AC/heap.h"

int fn_8023FBF4(void);
Block* fn_80077F98(Heap* h, int size);
void fn_8031DD44(void* mutex); /* OSLockMutex */
void fn_8031DE20(void* mutex); /* OSUnlockMutex */

void* fn_80078D9C(u32 size, const char* name, int flags) {
    Block* b;
    int i;
    fn_8031DD44(lbl_803CD8A8.mutex);
    i = fn_8023FBF4();
    fn_8031DD44(lbl_803CD8A8.mutex);
    b = fn_80077F98(lbl_803CD868[i], size);
    fn_8031DE20(lbl_803CD8A8.mutex);
    fn_8031DE20(lbl_803CD8A8.mutex);
    return b + 1;
}
