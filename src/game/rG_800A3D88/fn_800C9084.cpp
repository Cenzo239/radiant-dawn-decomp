/* Screen fade / flash / wipe processes: their scripts, the state getters of
   the fade (fn_800C7F90..fn_800C7FF4), the creation of the four effect
   processes (fn_800C9084) and the "kill unless it is one of ours" walk
   callback (fn_800C91C8).

   The scripts are the start of the .data of the original translation unit
   (lbl_80382930; the unit begins with fn_800C7B74), and fn_800C9084 and
   fn_800C91C8 reach them through one pooled base:
       +0x00 sFade   +0x18 jump table   +0x40 sFlash   +0x58 sWipe
       +0x70 lbl_803829A0 (grab)        +0x80 sForce   +0x98 lbl_803829C8
   The jump table is fn_800C8000's and lies between the first script and the
   second, so the real fn_800C8000 (matched in fn_800C8000.cpp) is repeated
   here to put the scripts at their real offsets. Needs
   fn_800C9084.symbols.json ("...data.0" = lbl_80382930).
   sFade stands before the getters because its name is in the constant pool
   between the constants of fn_800C7B74 and those of fn_800C8000 (0x804CD5C0). */
#include "game/rG_800A3D88/types.h"
#pragma auto_inline off
#pragma readonly_strings on /* the names of the processes are .sdata2 and .rodata */

extern "C" {
void fn_800C7B74(void*);
void fn_800C83DC(void*);
void fn_800C87A0(void*);
void fn_800C8D1C(void*);
void fn_800C8D80(void*);
void fn_800C9108();
struct Ph { u8 p[0x54]; struct Fd* m54; };
#if TARGET_PC
FE10_PROTO Ph* fn_80081050(void*, p32arg);
#else
Ph* fn_80081050(void*, int);
#endif
extern u8 lbl_803829D8[]; /* E_Pause, fn_800C9718.cpp */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80382930[], lbl_80382970[], lbl_803829A0[];
#define sFade lbl_80382930
#define sFlash lbl_80382970
#define sWipe (lbl_80382970 + 0x18)
#define sForce (lbl_803829A0 + 0x10)
#else
static void* sFade[] = {
    (void*)0x2003, (void*)"E_Fade", (void*)0x54911001, (void*)0x201A, (void*)fn_800C7B74, (void*)0
};
#endif

/* The effect processes: m30 mode, m32 state bits, m48 copy of the frame (the fades only). */
struct FadeG { u8 pad[0x30]; u8 m30; u8 pad31; u16 m32; u8 pad34[0x14]; void* m48; };
#if TARGET_PC
extern FadeG* lbl_804CB6D0;
extern FadeG* lbl_804CB6D4;
extern FadeG* lbl_804CB6D8;
extern FadeG* lbl_804CB6DC;
#else
FadeG* lbl_804CB6D0; /* of sForce: a second fade, drawn over everything */
FadeG* lbl_804CB6D4; /* of sFade: the screen fade */
FadeG* lbl_804CB6D8; /* of sFlash: a flash of one colour */
FadeG* lbl_804CB6DC; /* of sWipe: a black bar that moves over the screen */
#endif

u32 fn_800C7F90() {
    return lbl_804CB6D4->m32 & 1;
}

BOOL fn_800C7FA0() {
    BOOL r = 0;
    u16 v = lbl_804CB6D4->m32;
    if ((v & 2) && (v & 4)) {
        r = 1;
    }
    return r;
}

BOOL fn_800C7FC4() {
    BOOL r = 0;
    u16 v = lbl_804CB6D4->m32;
    if ((v & 2) && (v & 8)) {
        r = 1;
    }
    return r;
}

u16 fn_800C7FE8() {
    return lbl_804CB6D4->m32;
}

u8 fn_800C7FF4() {
    return lbl_804CB6D4->m30;
}

#if !TARGET_PC
// Screen fade: start one of the fade modes.
struct Fd { u8 p[0x30]; u8 mode; u8 p31; u16 st; u16 t; u16 n; f32 from; f32 to; int col; u8 p44[4]; void* buf; u8 tex[1]; };
extern void* lbl_803829A0[];
u32 fn_8030585C(int, int, int, int, int);
void* fn_80079958(u32, int);
void DCInvalidateRange(void*, u32);
void fn_80305A40(void*, void*, int, int, int, int, int, int);
void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
static inline void Grab(Fd* f) {
    u32 sz = fn_8030585C(0x260, 0x1C0, 4, 0, 0);
    if (f->buf == NULL) f->buf = fn_80079958(sz, 0x40);
    DCInvalidateRange(f->buf, sz);
    fn_80305A40(f->tex, f->buf, 0x260, 0x1C0, 4, 0, 0, 0);
    fn_80305C94(f->tex, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    Ph* q = fn_80081050(lbl_803829A0, 6);
    q->m54 = f;
}

void fn_800C8000(Fd* f, u32 mode, int time) {
    if (time == 0 || !(f->st & 0xD) || f->mode != mode) {
        f->mode = mode;
        f->st = 1;
        f->t = 0;
        f->n = (f32)time / 16.666666f;
        switch (mode) {
        case 0:
            f->st = 2;
            f->to = 0.0f;
            f->col = 0;
            break;
        case 1:
            f->st = 6;
            f->to = 1.0f;
            f->col = 0xFF;
            break;
        case 2:
            f->from = 1.0f;
            f->to = 0.0f;
            f->col = 0xFF;
            break;
        case 3:
            f->st |= 4;
            f->from = 0.0f;
            f->to = 1.0f;
            f->col = 0xFF;
            break;
        case 4:
            f->st = 10;
            f->to = 1.0f;
            f->col = -1;
            break;
        case 5:
            f->from = 1.0f;
            f->to = 0.0f;
            f->col = -1;
            break;
        case 6:
            f->st |= 8;
            f->from = 0.0f;
            f->to = 1.0f;
            f->col = -1;
            break;
        case 7:
            f->from = 1.0f;
            f->to = 0.0f;
            f->col = -1;
            Grab(f);
            break;
        case 8:
            f->mode = 7;
            f->st = 2;
            f->from = 1.0f;
            f->to = 1.0f;
            f->n = 0xFFFF;
            f->col = -1;
            Grab(f);
            break;
        case 9:
            if (f->buf == NULL) {
                f->st = 2;
                f->to = 0.0f;
                f->col = 0;
            } else {
                f->mode = 7;
                f->from = 1.0f;
                f->to = 0.0f;
                f->col = -1;
            }
            break;
        }
    }
}

extern const char lbl_804CD5E0[]; /* "E_Flash", in fn_800C87A0.cpp */
static void* sFlash[] = {
    (void*)0x2003, (void*)lbl_804CD5E0, (void*)0x54911001, (void*)0x201A, (void*)fn_800C83DC, (void*)0
};
static void* sWipe[] = {
    (void*)0x2003, (void*)"E_Wipe", (void*)0x54911001, (void*)0x201A, (void*)fn_800C87A0, (void*)0
};
void* lbl_803829A0[] = {
    (void*)0x100A, (void*)0x200F, (void*)fn_800C8D1C, (void*)0
};
static void* sForce[] = {
    (void*)0x2003, (void*)"E_ForceFade", (void*)0x54911001, (void*)0x201A, (void*)fn_800C8D80, (void*)0
};
#endif

void fn_800C9084(void) {
    lbl_804CB6D4 = (FadeG*)fn_80081050(sFade, 8);
    lbl_804CB6D4->m48 = NULL;
    lbl_804CB6D0 = (FadeG*)fn_80081050(sForce, 8);
    lbl_804CB6D8 = (FadeG*)fn_80081050(sFlash, 8);
    lbl_804CB6D8->m32 = 0;
    lbl_804CB6DC = (FadeG*)fn_80081050(sWipe, 8);
    lbl_804CB6DC->m32 = 0;
}

#if !TARGET_PC
/* script of the process fn_800C916C starts and fn_800C919C ends */
void* lbl_803829C8[4] = {(void*)0x201A, (void*)fn_800C9108, (void*)0, (void*)0};
#endif

struct P { void* script; u8 pad[0x14]; u32 m18; u8 pad1c[0xF]; u8 m2b; };
void fn_800893C4(P*);

void fn_800C91C8(P* p) {
    if (p->m2b == 0x7B) return;
    if (p->script == lbl_803829D8) return;
    if (p->script == sFade) return;
    if (p->script == sForce) return;
    if (p->script == lbl_803829A0) return;
    if (p->m18 == 1) return;
    if (p->m18 == 7) return;
    fn_800893C4(p);
}
}
