/* DEMOInit.c of the Revolution SDK's DEMO library with the game's changes, 0x80234F1C-0x802356BC: the whole file with its
 * data (.sbss 0x804CBF20-0x804CBF48, .bss 0x8041F030-0x8041F090, .sdata lbl_804CAA90, the strings lbl_803726A8). The
 * comments give the SDK's names.
 *
 * fn_80234F1C  DEMOInit(mode)
 * fn_80235098  __DEMOInitRenderMode(mode): copies the caller's mode or picks the one of the TV format
 * fn_802352C8  __DEMOInitMem(): the GX FIFO and the two frame buffers from the MEM1 arena, then heaps with allocators over
 *              the rest of MEM1 and MEM2 (lbl_804CBF3C set; the game clears it), or the game's own memory (fn_800784E0,
 *              fn_800785FC) and a MEM2 heap with a second heap of 0x780000 bytes in it
 * fn_8023550C  DEMOBeforeRender()
 * fn_802355D4  DEMODoneRender() with DEMOSwapBuffers(), and the game's frame rate flags lbl_804CB5F4
 * fn_802356AC  DEMOGetRenderModeObj()
 * fn_802356B4  DEMOGetCurrentBuffer() */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on

typedef struct GXRenderModeObj {
    u32 viTVmode;
    u16 fbWidth, efbHeight, xfbHeight, viXOrigin, viYOrigin, viWidth, viHeight;
    u32 xFBmode;
    u8 field_rendering, aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} GXRenderModeObj;
struct MEMAllocator { void* funcs; void* heap; u32 heapParam1; u32 heapParam2; };

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_804CBF20;
extern void* lbl_804CBF24;
extern GXRenderModeObj* lbl_804CBF28;
extern u32 lbl_804CBF2C;
extern void* lbl_804CBF30;
extern void* lbl_804CBF34;
extern void* lbl_804CBF38;
extern u32 lbl_804CBF3C;
extern void* lbl_804CBF40;
extern GXRenderModeObj lbl_8041F030;
extern MEMAllocator lbl_8041F070;
extern MEMAllocator lbl_8041F080;
extern u8 lbl_804CAA90;
#else
void* lbl_804CBF20;            /* DefaultFifo */
void* lbl_804CBF24;            /* DefaultFifoObj */
GXRenderModeObj* lbl_804CBF28; /* rmode */
u32 lbl_804CBF2C;              /* size of a frame buffer */
void* lbl_804CBF30;            /* DemoFrameBuffer1 */
void* lbl_804CBF34;            /* DemoFrameBuffer2 */
void* lbl_804CBF38;            /* DemoCurrentBuffer */
u32 lbl_804CBF3C;              /* use heaps of the SDK for all of the memory */
void* lbl_804CBF40;            /* the heap of 0x780000 bytes in MEM2 (fn_80079940 allocates from it) */
GXRenderModeObj lbl_8041F030;  /* rmodeobj */
MEMAllocator lbl_8041F070;     /* DemoAllocator1: MEM1 */
MEMAllocator lbl_8041F080;     /* DemoAllocator2: MEM2 */
u8 lbl_804CAA90 = 1;           /* DemoFirstFrame */
#endif
extern u32 lbl_804CB5F0;          /* retrace count at the start of the frame */
extern volatile u32 lbl_804CB5F4; /* 1 wait for a second retrace, 4 the frame took longer than one, 8 do not look */

extern GXRenderModeObj lbl_803A03F8; /* GXNtsc480IntDf */
extern GXRenderModeObj lbl_803A0470; /* GXPal528IntDf */
extern GXRenderModeObj lbl_803A04AC; /* GXEurgb60Hz480IntDf */
extern GXRenderModeObj lbl_803A0434; /* GXMpal480IntDf */

void DVDInit(void);
void OSPanic(const char*, int, const char*, ...);
u32 OSGetMEM1ArenaLo(void);
u32 OSGetMEM1ArenaHi(void);
u32 OSGetMEM2ArenaLo(void);
u32 OSGetMEM2ArenaHi(void);
void OSSetMEM1ArenaLo(u32);
void OSSetMEM2ArenaLo(u32);
int VIGetTvFormat(void);
void* GXInit(void*, u32);
void fn_8032FAD0(void);                                  /* VIInit */
void fn_802F1AB0(void);                                  /* CARDInit */
void fn_80303624(void);                                  /* GXInvalidateVtxCache */
void fn_80303CB4(void);                                  /* GXDrawDone */
void fn_80304638(const GXRenderModeObj*, GXRenderModeObj*, u16, u16); /* GXAdjustForOverscan */
void fn_80304770(int, int, u16, u16);                    /* GXSetDispCopySrc */
void fn_803047F0(u16, u16);                              /* GXSetDispCopyDst */
f32 fn_80304978(u16, u16);                               /* GXGetYScaleFactor */
int fn_80304BA8(f32);                                    /* GXSetDispCopyYScale */
void fn_80304CEC(u8, u8 (*)[2], int, u8*);               /* GXSetCopyFilter */
void fn_80304ED0(int);                                   /* GXSetDispCopyGamma */
void fn_80304EE4(void*, int);                            /* GXCopyDisp */
void fn_803061BC(void);                                  /* GXInvalidateTexAll */
void fn_80307854(int, int);                              /* GXSetPixelFmt */
void fn_80308054(f32, f32, f32, f32, f32, f32, u32);     /* GXSetViewportJitter */
void fn_80308090(f32, f32, f32, f32, f32, f32);          /* GXSetViewport */
void fn_803080DC(int, int, u16, u16);                    /* GXSetScissor */
void* fn_8030E294(u32 start, u32 size, int);             /* MEMCreateExpHeapEx */
u32 fn_8030ECD8(MEMAllocator*, u32 size);                /* MEMAllocFromAllocator */
void fn_8030ECF8(MEMAllocator*, void* heap, int align);  /* MEMInitAllocatorForExpHeap */
void fn_80330018(void);                                  /* VIWaitForRetrace */
void fn_803304B4(GXRenderModeObj*);                      /* VIConfigure */
void fn_80330F9C(void);                                  /* VIFlush */
void fn_803310B0(void*);                                 /* VISetNextFrameBuffer */
void fn_8033111C(int);                                   /* VISetBlack */
u32 fn_80331194(void);                                   /* VIGetRetraceCount */
u32 fn_8033119C(void);                                   /* VIGetNextField */
/* the game's */
void fn_800784E0(void);
void fn_800785FC(const char* name, u32 size); /* creates a heap */
void fn_80021860(int, int, int);
void fn_80021FEC(int);

void fn_80235098(const GXRenderModeObj* m);
void fn_802352C8(void);

void fn_80234F1C(const GXRenderModeObj* m) {
    u16 lines;
    DVDInit();
    fn_8032FAD0();
    fn_802F1AB0();
    fn_80235098(m);
    fn_802352C8();
    lbl_804CBF24 = GXInit(lbl_804CBF20, 0x80000);
    fn_80308090(0.0f, 0.0f, lbl_804CBF28->fbWidth, lbl_804CBF28->efbHeight, 0.0f, 1.0f);
    fn_803080DC(0, 0, lbl_804CBF28->fbWidth, lbl_804CBF28->efbHeight);
    lines = fn_80304BA8(fn_80304978(lbl_804CBF28->efbHeight, lbl_804CBF28->xfbHeight));
    fn_80304770(0, 0, lbl_804CBF28->fbWidth, lbl_804CBF28->efbHeight);
    fn_803047F0(lbl_804CBF28->fbWidth, lines);
    fn_80304CEC(lbl_804CBF28->aa, lbl_804CBF28->sample_pattern, 1, lbl_804CBF28->vfilter);
    fn_80304ED0(0);
    if (lbl_804CBF28->aa) fn_80307854(2, 0); else fn_80307854(1, 0);
    fn_80304EE4(lbl_804CBF34, 1);
    fn_803304B4(lbl_804CBF28);
    fn_803310B0(lbl_804CBF30);
    lbl_804CBF38 = lbl_804CBF34;
    fn_80330F9C();
    fn_80330018();
    if (lbl_804CBF28->viTVmode & 1) fn_80330018();
}

void fn_80235098(const GXRenderModeObj* m) {
    if (m != NULL) {
        lbl_8041F030 = *m;
        lbl_804CBF28 = &lbl_8041F030;
    } else {
        switch (VIGetTvFormat()) {
        case 0: lbl_804CBF28 = &lbl_803A03F8; break;
        case 1: lbl_804CBF28 = &lbl_803A0470; break;
        case 5: lbl_804CBF28 = &lbl_803A04AC; break;
        case 2: lbl_804CBF28 = &lbl_803A0434; break;
        default:
            OSPanic("DEMOInit.c", 0xbf, "DEMOInit: invalid TV format\n");
        }
        fn_80304638(lbl_804CBF28, &lbl_8041F030, 0, 0x10);
        lbl_804CBF28 = &lbl_8041F030;
    }
}

#define RUP32(x) (((u32)(x) + 0x1f) & ~0x1f)
static inline void* MkHeap(u32 a, u32 sz) { return fn_8030E294(a, sz, 0); }

void fn_802352C8(void) {
    u32 lo;
    u32 hi;
    void* h;
    u32 sz;
    u32 k;

    lo = OSGetMEM1ArenaLo();
    hi = OSGetMEM1ArenaHi();
    sz = ((lbl_804CBF28->fbWidth + 0xf) & 0xfff0) * lbl_804CBF28->xfbHeight * 2;
    lbl_804CBF20 = (void*)RUP32(lo);
    lbl_804CBF30 = (void*)RUP32((u32)lbl_804CBF20 + 0x80000);
    lbl_804CBF2C = sz;
    lbl_804CBF34 = (void*)RUP32((u32)lbl_804CBF30 + sz);
    OSSetMEM1ArenaLo(RUP32((u32)lbl_804CBF34 + sz));
    if (lbl_804CBF3C != 0) {
        lo = OSGetMEM1ArenaLo();
        hi = OSGetMEM1ArenaHi();
        h = MkHeap(lo, hi - lo);
        if (h == NULL) OSPanic("DEMOInit.c", 0x101, "MEM1 heap allocation error.\n");
        OSSetMEM1ArenaLo(hi);
        fn_8030ECF8(&lbl_8041F070, h, 0x20);
        lo = OSGetMEM2ArenaLo();
        hi = OSGetMEM2ArenaHi();
        h = MkHeap(lo, hi - lo);
        if (h == NULL) OSPanic("DEMOInit.c", 0x10c, "MEM2 heap allocation error.\n");
        OSSetMEM2ArenaLo(hi);
        fn_8030ECF8(&lbl_8041F080, h, 0x20);
    } else {
        fn_800784E0();
        fn_800785FC("Base", 0x500000);
        lo = OSGetMEM2ArenaLo();
        hi = OSGetMEM2ArenaHi();
        h = fn_8030E294(lo, hi - lo, 4);
        if (h == NULL) OSPanic("DEMOInit.c", 0x13c, "MEM2 heap allocation error.\n");
        OSSetMEM2ArenaLo(hi);
        fn_8030ECF8(&lbl_8041F080, h, 0x20);
        k = fn_8030ECD8(&lbl_8041F080, 0x780000);
        if (k == 0) OSPanic("DEMOInit.c", 0x147, "ExtMemHeap allocation error.\n");
        lbl_804CBF40 = fn_8030E294(k, 0x780000, 4);
        if (lbl_804CBF40 == NULL) OSPanic("DEMOInit.c", 0x14d, "ExtMemHeap creation error.\n");
    }
}

void fn_8023550C(void) {
    GXRenderModeObj* rmode;

    lbl_804CB5F0 = fn_80331194();
    rmode = lbl_804CBF28;
    if (rmode->field_rendering) {
        fn_80308054(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f, fn_8033119C());
    } else {
        fn_80308090(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f);
    }
    fn_80303624();
    fn_803061BC();
}

void fn_802355D4(void) {
    void* n;
    fn_80021860(1, 3, 1);
    fn_80021FEC(1);
    fn_80304EE4(lbl_804CBF38, 1);
    fn_80303CB4();
    if (lbl_804CB5F0 != fn_80331194() && !(lbl_804CB5F4 & 8)) {
        lbl_804CB5F4 |= 4;
    }
    fn_803310B0(lbl_804CBF38);
    if (lbl_804CAA90 != 0) {
        fn_8033111C(0);
        lbl_804CAA90 = 0;
    }
    fn_80330F9C();
    if (lbl_804CB5F4 & 1) {
        if (!(lbl_804CB5F4 & 4)) {
            fn_80330018();
        }
        lbl_804CB5F4 &= ~4;
    }
    fn_80330018();
    n = lbl_804CBF30;
    if (lbl_804CBF38 == lbl_804CBF30) {
        n = lbl_804CBF34;
    }
    lbl_804CBF38 = n;
}

GXRenderModeObj* fn_802356AC(void) {
    return lbl_804CBF28;
}

void* fn_802356B4(void) {
    return lbl_804CBF38;
}
}
