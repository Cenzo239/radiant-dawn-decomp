#ifndef RF_8017F400_U_801D0868_H
#define RF_8017F400_U_801D0868_H

/* The variables of the original file 0x801D0868..0x801D0A40 (the 2D matrix stack and the wide-screen flag), in address
 * order: .bss 0x8041ED10, .sdata 0x804CA900, .sbss 0x804CB9F0. It defines data, so only files whose functions are all in
 * this unit include it. C and C++ files share it: include it after the basic types. Names are guesses. */

/* The record with which __register_global_object chains the destructor of a global object. */
typedef struct DtorRecord {
    struct DtorRecord* next;
    void* dtor;
    void* obj;
} DtorRecord;

/* Reads files of an archive in the NAND memory (fn_8025F4E0..fn_8025F598); fn_8025F41C constructs one, fn_8025F43C
 * destroys it. */
typedef struct NandArcReader {
    void* vt;          /* 0x00: lbl_80391910 */
    int x4[2];
    int semaphore[3];  /* 0x0C: OSSemaphore: a read waits on it for a free request */
    void* requests;    /* 0x18: memory of the requests */
    void* requestHeap; /* 0x1C: the unit heap in it */
    int file[0x23];    /* 0x20: NANDFileInfo of the archive */
    int arc[7];        /* 0xAC: ARCHandle */
    void* block;       /* 0xC8: a third block of memory; 0 = no archive is open */
} NandArcReader;

/* The matrix of the 2D layer (Prim2D.c: fn_8007E4C4 returns it, fn_8007E478 sets it) and the depth that goes with it. */
typedef struct Saved2D {
    f32 mtx[3][4];
    f32 z;             /* 0x30 */
} Saved2D;

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern DtorRecord lbl_8041ED10;
extern NandArcReader lbl_8041ED1C;
extern Saved2D lbl_8041EDE8[4];
extern Saved2D* lbl_804CA900;
extern u8 lbl_804CB9F0;
#else
DtorRecord lbl_8041ED10;    /* of lbl_8041ED1C */
NandArcReader lbl_8041ED1C; /* only constructed and destroyed: no function of the DOL uses it */
Saved2D lbl_8041EDE8[4];    /* the matrix stack; it grows down */
Saved2D* lbl_804CA900 = lbl_8041EDE8 + 4; /* its top: fn_801D087C pushes, fn_801D08E4 pops */
u8 lbl_804CB9F0;            /* the screen is wide (16:9) */
#endif
#ifdef __cplusplus
}
#endif

#endif
