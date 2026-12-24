/* The .bss of the copy request thread's translation unit (fn_802381C8 takes a request from a queue, copies the memory
   block and calls the request's callback), 0x2358 bytes at lbl_80423120, and its .sbss, 0x804CBF80-0x804CBF90, defined
   once so that a merged source has one copy. fn_8023825C reaches the .bss through the section base, the other functions
   by name.
   An object that starts at a DOL label carries the label as its name.
   C and C++; include after a header with the types u8 and u32 (types.h or m2c_prelude.h). */
#ifndef RI_COPYREQ_BSS_H
#define RI_COPYREQ_BSS_H
#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80423120[0x20];
extern u8 lbl_80423140[0x2338];
extern void* lbl_804CBF80;
extern u32 lbl_804CBF84;
extern void* lbl_804CBF88;
extern void* lbl_804CBF8C;
#define sThread (lbl_80423140 + 0x20)
#define sStack (lbl_80423140 + 0x338)
#else
u8 lbl_80423120[0x20];      /* +0x000 queue of the posted requests */
u8 lbl_80423140[0x20];      /* +0x020 queue of the free requests */
static u8 sThread[0x318];   /* +0x040 OSThread */
static u8 sStack[0x2000];   /* +0x358 its stack */
void* lbl_804CBF80;         /* the requests, 0x18 bytes each */
u32 lbl_804CBF84;           /* number of requests */
void* lbl_804CBF88;         /* message array of the queue of posted requests */
void* lbl_804CBF8C;         /* message array of the queue of free requests */
#endif
#define sQ1 lbl_80423120
#define sQ2 lbl_80423140
#ifdef __cplusplus
}
#endif
#endif
