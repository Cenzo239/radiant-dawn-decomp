/* Walk both block lists of a heap, to the last block and back: what is left of a consistency check */
#include "game/rJ_800799AC/heap.h"
#if TARGET_PC
/* Host: Heap/Block keep the Wii layout with 32-bit link fields (window offsets). */
#define P32F(p, off) ((s8*)fe10_p32(*(u32*)((s8*)(p) + (off))))
void fn_80078484(Heap* h) {
    s8 *var_r3;
    s8 *var_r4;
    s8 *var_r4_2;
    s8 *var_r5;

    var_r4 = P32F(h, 0x14);
    var_r5 = NULL;
    while (var_r4 != NULL) {
        var_r5 = var_r4;
        var_r4 = P32F(var_r4, 0xC);
    }
    for (var_r4_2 = var_r5; var_r4_2 != NULL; var_r4_2 = P32F(var_r4_2, 8)) {
    }
    var_r3 = P32F(h, 0x18);
    while (var_r3 != NULL) {
        var_r5 = var_r3;
        var_r3 = P32F(var_r3, 0xC);
    }
    for (; var_r5 != NULL; var_r5 = P32F(var_r5, 8)) {
    }
}
#else
void fn_80078484(Heap* h) {
    Block* b = h->used;
    Block* last = 0;
    while (b != 0) {
        last = b;
        b = b->next;
    }
    for (b = last; b != 0; b = b->prev) {
    }
    b = h->free;
    while (b != 0) {
        last = b;
        b = b->next;
    }
    for (; last != 0; last = last->prev) {
    }
}
#endif
