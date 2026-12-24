/* The .bss of the THP video decode thread's translation unit (THPVideoDecode.c of the DolphinSDK THPPlayer sample; the
   comments give the sample's names), 0x1370 bytes at lbl_80421DB0, defined once so that a merged source has one copy.
   fn_80237CF8 and fn_80238020 reach the objects through the section base, the other functions by name.
   An object that starts at a DOL label carries the label as its name.
   C and C++; include after a header with the types u8 and u32 (types.h or m2c_prelude.h). */
#ifndef RI_THP_VIDEO_BSS_H
#define RI_THP_VIDEO_BSS_H
#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80421DB0[0x1318];
extern u8 lbl_804230C8[0x20];
extern u8 lbl_804230E8[0x38];
#define sStack (lbl_80421DB0 + 0x318)
#define mQ1 ((u32*)(lbl_804230E8 + 0x20))
#define mQ2 ((u32*)(lbl_804230E8 + 0x2C))
#else
u8 lbl_80421DB0[0x318];     /* +0x0000 VideoDecodeThread (OSThread) */
static u8 sStack[0x1000];   /* +0x0318 VideoDecodeThreadStack */
u8 lbl_804230C8[0x20];      /* +0x1318 FreeTextureSetQueue */
u8 lbl_804230E8[0x20];      /* +0x1338 DecodedTextureSetQueue */
static u32 mQ1[3];          /* +0x1358 FreeTextureSetMessage */
static u32 mQ2[3];          /* +0x1364 DecodedTextureSetMessage */
#endif
#define sThread lbl_80421DB0
#define sQ1 lbl_804230C8
#define sQ2 lbl_804230E8
#ifdef __cplusplus
}
#endif
#endif
