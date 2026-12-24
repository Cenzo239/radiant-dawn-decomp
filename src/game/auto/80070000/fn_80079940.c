/* Allocate from the SDK heap lbl_804CBF40, bottom up (fn_80079958 allocates from its end). Size and alignment are rounded
 * up to 32 bytes. */
#include "game/rJ_800799AC/heap.h"

extern u32 lbl_804CBF40;
void* fn_8030E344(u32 heap, u32 size, int align); /* MEMAllocFromExpHeapEx */

void* fn_80079940(u32 size, u32 align) {
    return fn_8030E344(lbl_804CBF40, (size + 0x1F) & ~0x1F, (align + 0x1F) & ~0x1F);
}
