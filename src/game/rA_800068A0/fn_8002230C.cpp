#include "game/rA_800068A0/types.h"

/* fn_8002230C: GX state cache reset. Every cached key goes back to -1, the channel colours are
 * sent again, and the TEV swap / konst flushes (fn_800221BC, then fn_800220B0) run inline.
 *
 * The sine table and the caches are separate objects of this translation unit, pooled in .bss in
 * definition order. C++ keeps that order; C emits tentative definitions in order of first use. */

typedef struct GXColor8 { u8 r, g, b, a; } GXColor8;

s16 lbl_803B7878[0x4000];   /* sine table, filled by fn_8001E44C */
u32 lbl_803BF878[16];
u32 lbl_803BF8B8[16];
u32 lbl_803BF8F8[16];
u32 lbl_803BF938[16];
u32 lbl_803BF978[16];
u32 lbl_803BF9B8[16];
u32 lbl_803BF9F8[8];
u32 lbl_803BFA18[16];       /* konst colour selections */
u32 lbl_803BFA58[16];       /* konst alpha selections */
u32 lbl_803BFA98[16];       /* swap modes */
u32 lbl_803BFAD8[64];

extern "C" {
extern u32 lbl_804CB0B8;
extern u32 lbl_804CB0BC;
extern u32 lbl_804CB0C0;
extern u32 lbl_804CB0C4;
extern u32 lbl_804CB0C8;
extern u32 lbl_804CB0CC;
extern u32 lbl_804CB0D0;
extern u32 lbl_804CB0D4;
extern u8 lbl_804CB0D8;
extern u32 lbl_804CB0DC;
extern u32 lbl_804CB0E0;
extern u8 lbl_804CB0E4;
extern u8 lbl_804CB0E5;
extern u8 lbl_804CB0E6;
extern u8 lbl_804CB0E7;
extern u8 lbl_804CB0E8;
extern u8 lbl_804CB0E9;     /* a konst selection may be set */
extern u8 lbl_804CB0EA;     /* a swap mode may be set */
extern const GXColor8 lbl_804CCC5C;
extern const GXColor8 lbl_804CCC60;

extern void fn_803055E4(int ch, GXColor8 c);
extern void fn_803056BC(int ch, GXColor8 c);
extern void fn_80306EFC(int stage, int sel);
extern void fn_80306F4C(int stage, int sel);
extern void fn_80306F9C(int stage, int ras, int tex);
extern void fn_803077C4(int enable);
extern void fn_80307798(int enable);
void fn_8002230C(void);
}

/* Repeated from fn_8001E1A4.cpp, where it is matched: an earlier function of this translation unit
 * has to use the pool before fn_8002230C, or the address of the pool is scheduled differently. */
extern "C" f64 fn_80295940(f64);
extern "C" void fn_80006D00(f32);
extern "C" void fn_8001E44C(void) {
    int i;
    for (i = 0; i < 0x4000; i++) {
        f32 v = fn_80295940(6.2831855f * i / 16384.0f);
        v *= 16384.0f;
        lbl_803B7878[i] = v;
    }
    fn_80006D00(1.0f);
}

/* Inline copy of fn_800221BC. */
static inline void FlushSwapModes(void) {
    int i;
    if (lbl_804CB0EA == 0) return;
    for (i = 0; i < 16; i++) {
        if (lbl_803BFA98[i] != 0) {
            fn_80306F9C(i, 0, 0);
            lbl_803BFA98[i] = 0;
            lbl_804CB0EA = 1;
        }
    }
    lbl_804CB0EA = 0;
}

/* Inline copy of fn_800220B0. */
static inline void FlushKonstSels(void) {
    int i;
    if (lbl_804CB0E9 == 0) return;
    for (i = 0; i < 16; i++) {
        if (lbl_803BFA18[i] != 0) {
            fn_80306EFC(i, 0);
            lbl_803BFA18[i] = 0;
            lbl_804CB0E9 = 1;
        }
        if (lbl_803BFA58[i] != 0) {
            fn_80306F4C(i, 0);
            lbl_803BFA58[i] = 0;
            lbl_804CB0E9 = 1;
        }
    }
    lbl_804CB0E9 = 0;
}

#pragma use_lmw_stmw on
void fn_8002230C(void) {
    int i;
    for (i = 0; i < 16; i++) {
        lbl_803BF878[i] = -1;
        lbl_803BF8F8[i] = -1;
        lbl_803BF938[i] = -1;
        lbl_803BF978[i] = -1;
        lbl_803BF9B8[i] = -1;
        lbl_803BF8B8[i] = -1;
        lbl_803BFA98[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        lbl_803BF9F8[i] = -1;
    }
    for (i = 0; i < 64; i++) {
        lbl_803BFAD8[i] = -1;
    }
    lbl_804CB0B8 = -1;
    lbl_804CB0BC = -1;
    lbl_804CB0C0 = -1;
    lbl_804CB0C4 = -1;
    lbl_804CB0C8 = -1;
    lbl_804CB0CC = -1;
    lbl_804CB0DC = -1;
    lbl_804CB0E0 = -1;
    lbl_804CB0D0 = -1;
    lbl_804CB0D4 = -1;
    lbl_804CB0D8 = 0;
    lbl_804CB0E4 = 0;
    lbl_804CB0E5 = 0;
    lbl_804CB0E6 = 0;
    lbl_804CB0E7 = 0;
    lbl_804CB0E8 = 1;
    fn_803055E4(4, lbl_804CCC5C);
    fn_803056BC(4, lbl_804CCC60);
    fn_803077C4(0);
    fn_80307798(1);
    lbl_804CB0EA = 1;
    lbl_804CB0E9 = 1;
    FlushSwapModes();
    FlushKonstSels();
}
