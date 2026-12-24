/* fn_800787E4: destroy the most recently created heap. If it was the current one, the heap below it
 * becomes current. The first index lookup goes through a wrapper (one inline level deeper than the
 * others) and the table is indexed instead of walked; both decide the registers. */
#include "game/rJ_800799AC/heap.h"

extern "C" {

void fn_8031DD44(void* m);      /* OSLockMutex */
void fn_8031DE20(void* m);      /* OSUnlockMutex */
void fn_800C7B14(void* p, u32 n);
void fn_8023F7B0(int i);
void fn_8023FBEC(int i);

static inline int heapIndex(Heap* h) {
    int r = -1;
    int i;
    for (i = 0; i < 16; i++) {
        if (lbl_803CD868[i] == h) {
            r = i;
            break;
        }
    }
    return r;
}

static inline int lastHeapIndex(void) {
    return heapIndex(lbl_804CB5A8);
}

void fn_800787E4(void) {
    int i;
    int j;
    Heap* h;
    Heap* n;
    bool isCurrent;

    fn_8031DD44(lbl_803CD8A8.mutex);
    i = lastHeapIndex();
    j = heapIndex(lbl_804CB5B0);
    isCurrent = i == j;
    lbl_804CB5A8 = lbl_804CB5A8->below;
    h = lbl_803CD868[i];
    fn_800C7B14(h, h->size);
    fn_8023F7B0(heapIndex(h));
    n = lbl_804CB5A8;
    lbl_803CD868[i] = 0;
    if (n != 0) {
        j = heapIndex(n);
        if (isCurrent) {
            lbl_804CB5B0 = lbl_803CD868[j];
            fn_8023FBEC(j);
        }
    }
    fn_8031DE20(lbl_803CD8A8.mutex);
}

}
