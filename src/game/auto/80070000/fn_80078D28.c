/* Allocate from heap number i */
#include "game/rJ_800799AC/heap.h"

Block* fn_80077F98(Heap* h, int size);
void fn_8031DD44(void* mutex); /* OSLockMutex */
void fn_8031DE20(void* mutex); /* OSUnlockMutex */

void* fn_80078D28(int i, u32 size, const char* name, int flags) {
    Block* b;
    fn_8031DD44(lbl_803CD8A8.mutex);
    b = fn_80077F98(lbl_803CD868[i], size);
    fn_8031DE20(lbl_803CD8A8.mutex);
    return b + 1;
}
