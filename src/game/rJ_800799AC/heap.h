#ifndef RJ_800799AC_HEAP_H
#define RJ_800799AC_HEAP_H

#include "game/rJ_800799AC/types.h"
#include "game/rJ_800799AC/lock.h"

/* The game's heaps (0x80077F98..0x800799AC): 16 named heaps, one behind the other in the memory that the SDK's arena
 * leaves, each with a sorted list of free blocks. Blocks are aligned to 32 bytes. The types and the variables of the
 * translation unit, defined once so that a merged source has one copy, in address order: .bss 0x803CD868-0x803CD8C4,
 * .sbss 0x804CB5A0-0x804CB5B8, .sdata 0x804CA3B8. For C and C++. */

typedef struct Heap Heap;
typedef struct Block Block;

/* A link to a block or a heap */
#if TARGET_PC
/* Host: the heap keeps the Wii layout (32-byte block header, fn_80078484 walks it by
   raw offset), so the links are 32-bit window offsets. */
#ifdef __cplusplus
#define HEAP_LINK(T) FE10_P32(T)
#else
#define HEAP_LINK(T) u32
#endif
#else
#define HEAP_LINK(T) T*
#endif

/* Header of a block; its memory follows */
struct Block {
    u32 v0;
    u32 v4;
    HEAP_LINK(Block) prev; /* 0x08 */
    HEAP_LINK(Block) next; /* 0x0C */
    int size;              /* 0x10 with the header; negative: allocated from the top of the heap */
    HEAP_LINK(Heap) heap;  /* 0x14 */
    u8 p18[8];
};

struct Heap {
    u32 magic;             /* 0x00 "HEAP" */
    char name[12];         /* 0x04 */
    HEAP_LINK(Heap) below; /* 0x10 the heap created before this one */
    HEAP_LINK(Block) used; /* 0x14 */
    HEAP_LINK(Block) free; /* 0x18 */
    u32 size;              /* 0x1C */
    u8 p20[0x2C - 0x20];   /* the first block starts here */
    u32 v2C;               /* 0x2C */
};
#if TARGET_PC && defined(__cplusplus)
static_assert(sizeof(Block) == 0x20, "Block");
static_assert(sizeof(Heap) == 0x30, "Heap");
#endif

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Heap* lbl_803CD868[16];
extern LockRaw lbl_803CD8A8;
extern u8* lbl_804CB5A0;
extern u8* lbl_804CB5A4;
extern Heap* lbl_804CB5A8;
extern Heap* lbl_804CB5AC;
extern Heap* lbl_804CB5B0;
#else
Heap* lbl_803CD868[16]; /* the heaps by number, 0: none */
LockRaw lbl_803CD8A8;   /* held during every access; fn_80079990 constructs it */
u8* lbl_804CB5A0;       /* the memory for the heaps: start */
u8* lbl_804CB5A4;       /* end */
Heap* lbl_804CB5A8;     /* the heap created last: the next one starts at its end */
Heap* lbl_804CB5AC;     /* the same for heaps at the end of the memory. Always 0: nothing creates one */
Heap* lbl_804CB5B0;     /* the current heap: fn_80078CCC allocates from it */

/* An empty name for an allocation (second argument of fn_80078CCC). It belongs to an inline function that several files of
 * the original share; its only user is fn_8026C1C8. */
#pragma push
#pragma explicit_zero_data on /* zeros, but initialised: .sdata, not .sbss */
char lbl_804CA3B8[8] = "";
#pragma pop
#endif
#ifdef __cplusplus
}
#endif

#endif
