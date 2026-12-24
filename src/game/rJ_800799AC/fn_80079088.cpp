/* Game heaps: size of the largest free block of heap h (the current heap when h < 0),
 * minus the block header. */
#include "game/rJ_800799AC/heap.h"

extern "C" {
void fn_8031DD44(void* m);
void fn_8031DE20(void* m);

static inline u32 largest(Heap* h) {
    Block* b;
    u32 best = 0;
    for (b = h->free; b != 0; b = b->next) {
        if (b->size >= best) {
            best = b->size;
        }
    }
    return best - 0x20;
}

u32 fn_80079088(int h) {
    u32 r;
    fn_8031DD44(lbl_803CD8A8.mutex);
    if (h < 0) {
        r = largest(lbl_804CB5B0);
    } else {
        r = largest(lbl_803CD868[h]);
    }
    fn_8031DE20(lbl_803CD8A8.mutex);
    return r;
}
}
