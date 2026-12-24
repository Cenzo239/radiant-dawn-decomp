#include "game/rB_8002E1C4/types.h"

/* Notice frame: a rectangle with a moving colour gradient (process lbl_80379470; event command CreateNoticeFrame). */
extern const char lbl_80361390[0x200];
struct Col {
    u8 r, g, b, a;
    Col& operator=(const Col& o) { r = o.r; g = o.g; b = o.b; a = o.a; return *this; }
};
struct PalProc {
    u8 pad[0x30];
    s16 mode;
    Col* tbl;
    int x38, x3c, x40, x44;
};
extern "C" {
Col* fn_80078D9C(int n, const char* s, int k);
PalProc* fn_80083B84(void* cls);
#if TARGET_PC
FE10_PROTO PalProc* fn_80081050(void* cls, p32arg);
#else
PalProc* fn_80081050(void* cls, int k);
#endif

static inline void build(PalProc* p) {
    switch (p->mode) {
    case 0:
        for (int i = 0; i < 16; i++) {
            p->tbl[i].r = 0xff;
            p->tbl[i].g = i * 14;
            p->tbl[i].b = i * 8;
            p->tbl[i].a = 0xff;
            Col* d = &p->tbl[31 - i]; Col* s = &p->tbl[i]; *d = *s;
        }
        break;
    case 1:
        for (int i = 0; i < 16; i++) {
            p->tbl[i].r = 0x40;
            p->tbl[i].g = i * 4 + 0x80;
            p->tbl[i].b = 0x80;
            p->tbl[i].a = 0xff;
            Col* d = &p->tbl[31 - i]; Col* s = &p->tbl[i]; *d = *s;
        }
        break;
    }
}

void fn_80035364(PalProc* p) {
    p->tbl = fn_80078D9C(-0x80, lbl_80361390 + 0x1bb, 0);
    build(p);
}

static inline void setup(PalProc* p, int a, int b, int c, int d, int m) {
    p->x38 = a;
    p->x3c = b;
    p->x40 = c;
    p->x44 = d;
    p->mode = m;
}
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80379470[];
#else
void fn_800355C0(PalProc* p);
void fn_80035604(PalProc* p);

#pragma push
#pragma pool_strings off
#pragma readonly_strings on /* the name stands in .rodata, before the pool lbl_80361390 */
/* Process of the frame, started by the two functions below. The command words are explained above lbl_803789A0 in
   rA_800068A0/fn_80023360.cpp; 0x1008 ends another process of the same script. */
void* lbl_80379470[] = {
    (void*)0x2003, (void*)"E_NoticeFrame",
    (void*)0x1008,
    (void*)0x2004, (void*)fn_800355C0, /* frees the palette */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80035364, /* makes the palette */
    (void*)0x100A,
    (void*)0x201A, (void*)fn_80035604, /* draws the frame */
    0,
};
#pragma pop
#endif

#pragma use_lmw_stmw on
int fn_80036398(int a, int b, int c, int d) {
    if (fn_80083B84(lbl_80379470)) {
        PalProc* p = fn_80083B84(lbl_80379470);
        setup(p, a, b, c, d, 0);
        if (p->tbl) build(p);
    } else {
        PalProc* p = fn_80081050(lbl_80379470, 3);
        setup(p, a, b, c, d, 0);
        p->tbl = 0;
    }
    return 0;
}
int fn_80036654(int a, int b, int c, int d) {
    if (fn_80083B84(lbl_80379470)) {
        PalProc* p = fn_80083B84(lbl_80379470);
        setup(p, a, b, c, d, 1);
        if (p->tbl) build(p);
    } else {
        PalProc* p = fn_80081050(lbl_80379470, 3);
        setup(p, a, b, c, d, 1);
        p->tbl = 0;
    }
    return 0;
}
#pragma use_lmw_stmw reset
}
