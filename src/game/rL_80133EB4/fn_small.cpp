/* Small leaf functions and one-line wrappers across the region. */
#include "game/rL_80133EB4/types.h"
#pragma auto_inline off

extern "C" {

struct Sc; /* the map model */
extern Sc* fn_8013B9A8(void);
extern void fn_80144938(void*);
extern void fn_80145704(void*);
extern void fn_80146554(void*);
extern void fn_80082230(void*);
extern void fn_80081A90(void*);
extern void fn_80011274(void);
#if TARGET_PC
extern FE10_PROTO void fn_80011280(p32arg);
#else
extern void fn_80011280(int);
#endif
extern int fn_80011E80(void);
#if TARGET_PC
extern FE10_PROTO void fn_80141334(p32arg);
#else
extern void fn_80141334(int);
#endif
extern void fn_8001D424(void*);
#if TARGET_PC
extern FE10_PROTO void fn_8013602C(Sc*, p32arg, void*);
#else
extern void fn_8013602C(Sc*, int, void*);
#endif
extern void fn_801444B8(void);
extern void fn_800068EC(void*, void*, int);
extern void fn_8023F1A0(void*, int);
extern void fn_8023F880(void*);
extern void fn_800C835C(u8, int);

extern u8 lbl_80369BBC[];
extern void* lbl_804CB880;

struct Sc { u8 pad0[0x60]; u8 x60; };

struct P30 { u8 pad0[0x30]; void* x30; };

struct P14 { u8 pad0[0x14]; u8* x14; };
void fn_80143464(void) {
    fn_80011274();
    fn_80011280(0);
}

void fn_801435A4(void) {
    Sc* s = fn_8013B9A8();
    if (s && (s->x60 & 1)) {
        fn_80141334(fn_80011E80());
    }
}

struct P38 { u8 pad0[0x38]; void* x38; };
void fn_801442E0(P38* p) {
    fn_8013602C(fn_8013B9A8(), 0, fn_801444B8);
    fn_8001D424(p->x38);
}

void fn_80144BA8(void* p) { fn_80144938(p); }
void fn_8014597C(void* p) { fn_80145704(p); }
void fn_801469BC(void* p) { fn_80146554(p); }

void fn_801469C0(P30* p) {
    if (p->x30) fn_80081A90(p->x30);
}

void fn_80146A44(void* p) { fn_80082230(p); }
void fn_80146A48(void) {}

void* fn_801485FC(void) { return lbl_804CB880; }

void fn_80148604(void) { fn_800068EC(&lbl_804CB880, lbl_80369BBC, 0x80); }
void fn_80148618(void) { fn_8023F1A0(lbl_80369BBC, 0x80); }
void fn_80148628(void) { fn_8023F880(lbl_80369BBC); }

struct S2 { u8 pad0[0x1C]; u8 pad1C[0x19C - 0x1C]; s8 x19c[0x200 - 0x19C]; s8 x200; u8 pad201[7]; u32 x208[5]; u32 x21C[9]; u32 x240; };

u32 fn_8014A4C8(u8* p) {
    int i = (s8)p[0x200];
    if (i < 0) return 0;
    i = (s8)(p + i)[0x19C];
    if (i < 0) return 0;
    return *(u32*)(p + 0x208 + i * 4);
}

u32 fn_8014A578(u8* p) {
    if (p[0x1E8] != 0) return *(u32*)(p + 0x21C);
    if (*(u32*)(p + 0x240) == 0) return *(u32*)(p + 0x21C);
    return *(u32*)(p + 0x240);
}

void fn_8014ADCC(u8* p, int i) {
    if (p[0x1E8] != 0) return;
    *(u32*)(p + 0x240) = *(u32*)(p + 0x21C + i * 4);
}

u8* fn_8014ADEC(u8* p) { return p + (s8)p[0x200] * 0x18 + 0x1C; }

extern u8 lbl_804181AC[];
void fn_8014B544(void) { fn_800C835C(lbl_804181AC[0x1F2], 0x320); }

u32 fn_8014C828(void) { return *(u32*)(lbl_804181AC + 0x14); }

void fn_8014C598(void) {}
void fn_8014C838(void) {}

} /* extern "C" */
