#include "game/rA_800068A0/types.h"

/* The two functions of the GX state cache that address its .bss through one base, together with
 * the .bss itself: the sine table (filled by fn_8001E44C) and one key per cached setting.
 *
 * MWCC lays the objects a source defines out in definition order, and both functions reach them
 * from the start of that pool, so the arrays are defined here, before them. The setters that use one
 * or two arrays address them by name either way. fn_8001F5B8, fn_80020354, fn_80020764 and
 * fn_80020AE0, earlier in the same translation unit, use six or more by name: they only match while
 * the arrays are declared but not yet defined. */

typedef struct GXColor8 { u8 r, g, b, a; } GXColor8;
typedef struct GXBlock { u32 w[8]; } GXBlock;

/* Sine table, 0x4000 steps per turn; then the keys of GXSetTevOrder, GXSetTevOp, GXSetTevColorOp,
 * GXSetTevAlphaOp, GXSetTevColorIn, GXSetTevAlphaIn (one per stage), GXSetTexCoordGen2 (one per
 * coord), GXSetTevKColorSel, GXSetTevKAlphaSel, GXSetTevSwapMode (one per stage) and a copy of each
 * loaded texture object (GXLoadTexObj).
 * The .sbss of the translation unit (0x804CB0A8-0x804CB0F0) follows: the scratch buffer of
 * fn_80020E7C, the copy clear color and the keys of the settings that are not per stage. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
extern s16 lbl_803B7878[0x4000];
extern u32 lbl_803BF878[16];
extern u32 lbl_803BF8B8[16];
extern u32 lbl_803BF8F8[16];
extern u32 lbl_803BF938[16];
extern u32 lbl_803BF978[16];
extern u32 lbl_803BF9B8[16];
extern u32 lbl_803BF9F8[8];
extern u32 lbl_803BFA18[16];
extern u32 lbl_803BFA58[16];
extern u32 lbl_803BFA98[16];
extern GXBlock lbl_803BFAD8[8];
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
extern u8 lbl_804CB0E9;
extern u8 lbl_804CB0EA;
}
#else
s16 lbl_803B7878[0x4000];
u32 lbl_803BF878[16];
u32 lbl_803BF8B8[16];
u32 lbl_803BF8F8[16];
u32 lbl_803BF938[16];
u32 lbl_803BF978[16];
u32 lbl_803BF9B8[16];
u32 lbl_803BF9F8[8];
u32 lbl_803BFA18[16];
u32 lbl_803BFA58[16];
u32 lbl_803BFA98[16];
GXBlock lbl_803BFAD8[8];

void* lbl_804CB0A8;    /* scratch buffer, 0x40-aligned: fn_80020E7C grows it, fn_80020E34 frees it */
s32 lbl_804CB0AC;      /* its users: the last one that leaves frees it */
s32 lbl_804CB0B0;      /* its size */
GXColor8 lbl_804CB0B4; /* set by fn_80021754; main gives it to GXSetCopyClear every frame */
u32 lbl_804CB0B8;      /* GXSetCurrentMtx */
u32 lbl_804CB0BC;      /* GXSetZCompLoc */
u32 lbl_804CB0C0;      /* GXSetAlphaCompare */
u32 lbl_804CB0C4;      /* GXSetZMode */
u32 lbl_804CB0C8;      /* GXSetChanAmbColor, the color itself */
u32 lbl_804CB0CC;      /* GXSetChanMatColor, the same */
u32 lbl_804CB0D0;      /* GXSetChanCtrl for GX_COLOR0 */
u32 lbl_804CB0D4;      /* GXSetChanCtrl for GX_ALPHA0 */
u8 lbl_804CB0D8;       /* GXSetNumChans */
u32 lbl_804CB0DC;      /* GXSetCullMode */
u32 lbl_804CB0E0;      /* GXSetBlendMode */
u8 lbl_804CB0E4;       /* GXSetNumTevStages */
u8 lbl_804CB0E5;       /* GXSetNumTexGens */
u8 lbl_804CB0E6;       /* GXSetNumIndStages */
u8 lbl_804CB0E7;       /* probably GXSetAlphaUpdate; only the reset writes it, nothing reads it */
u8 lbl_804CB0E8;       /* probably GXSetColorUpdate; the same */
u8 lbl_804CB0E9;       /* set while a konst selection may be active: fn_800220B0 has work to do */
u8 lbl_804CB0EA;       /* set while a swap mode may be active: fn_800221BC has work to do */
#endif

extern "C" void fn_80306C18(int stage, u32 mode);

/* setTevOp: GXSetTevOp through the cache. It rewrites the stage's color/alpha
 * inputs and ops, so their keys are invalidated. */
extern "C" void fn_80021EF8(int i, u32 key) {
    if (key != lbl_803BF8B8[i]) {
        lbl_803BF8F8[i] = -1;
        lbl_803BF938[i] = -1;
        lbl_803BF978[i] = -1;
        lbl_803BF9B8[i] = -1;
        fn_80306C18(i, key);
        lbl_803BF8B8[i] = key;
    }
}

extern "C" {
extern void fn_803055E4(int ch, GXColor8 c);
extern void fn_803056BC(int ch, GXColor8 c);
extern void fn_80306EFC(s32 stage, u32 sel);
extern s32 fn_80306F4C(s32 stage, u32 sel);
extern s32 fn_80306F9C(s32 stage, s32 ras, s32 tex);
extern s32 fn_803077C4(s32 enable);
extern s32 fn_80307798(s32 enable);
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

/* The channel colours after a reset: two separate objects, the last ones of the translation
 * unit's .sdata2 (0x804CCC5C and 0x804CCC60). */
static const GXColor8 sAmbReset = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor8 sMatReset = {0xFF, 0xFF, 0xFF, 0xFF};

/* GX state cache reset. Every cached key goes back to -1, the channel colours are sent again,
 * and the TEV swap / konst flushes (fn_800221BC, then fn_800220B0) run inline. */
#pragma use_lmw_stmw on
extern "C" void fn_8002230C(void) {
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
        ((u32*)lbl_803BFAD8)[i] = -1;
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
    fn_803055E4(4, sAmbReset);
    fn_803056BC(4, sMatReset);
    fn_803077C4(0);
    fn_80307798(1);
    lbl_804CB0EA = 1;
    lbl_804CB0E9 = 1;
    FlushSwapModes();
    FlushKonstSels();
}
#pragma use_lmw_stmw off
