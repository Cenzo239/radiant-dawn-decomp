/* The .bss of the THP read thread's translation unit (THPRead.c of the DolphinSDK THPPlayer sample; the comments give
   the sample's names), 0x13F0 bytes at lbl_804209C0, and its .sbss, lbl_804CBF70, defined once so that a merged source
   has one copy.
   fn_80237A80 and fn_80237B78 reach the objects through the section base, the other functions by name.
   An object that starts at a DOL label carries the label as its name.
   C and C++; include after a header with the types u8 and u32 (types.h or m2c_prelude.h). */
#ifndef RI_THP_READ_BSS_H
#define RI_THP_READ_BSS_H
#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_804209C0[0x20];
extern u8 lbl_804209E0[0x20];
extern u8 lbl_80420A00[0x98];
extern u8 lbl_80420A98[0x1318];
extern int lbl_804CBF70;
#define mFree ((u32*)(lbl_80420A00 + 0x20))
#define mRead ((u32*)(lbl_80420A00 + 0x48))
#define mRead2 ((u32*)(lbl_80420A00 + 0x70))
#define sStack (lbl_80420A98 + 0x318)
#else
u8 lbl_804209C0[0x20];      /* +0x000 FreeReadBufferQueue */
u8 lbl_804209E0[0x20];      /* +0x020 ReadedBufferQueue */
u8 lbl_80420A00[0x20];      /* +0x040 ReadedBufferQueue2 */
static u32 mFree[10];       /* +0x060 FreeReadBufferMessage */
static u32 mRead[10];       /* +0x088 ReadedBufferMessage */
static u32 mRead2[10];      /* +0x0B0 ReadedBufferMessage2 */
u8 lbl_80420A98[0x318];     /* +0x0D8 ReadThread (OSThread) */
static u8 sStack[0x1000];   /* +0x3F0 ReadThreadStack */
int lbl_804CBF70;           /* ReadThreadCreated */
#endif
#define sFree lbl_804209C0
#define sRead lbl_804209E0
#define sRead2 lbl_80420A00
#define sThread lbl_80420A98
#ifdef __cplusplus
}
#endif
#endif
