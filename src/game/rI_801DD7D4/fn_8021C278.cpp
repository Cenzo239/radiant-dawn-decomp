/* fn_8021C278: starts the process that flips a card of the card selector: it turns the card half a turn from its angle
   in `n` frames (the card's own count unless n is positive), eased by curve `k`. The process is a child of `par`,
   which waits for it when `mode` is set (fn_80081194 is the blocking start). Field and local names are guesses. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
FE10_PROTO void* fn_80081194(void*, p32arg);
FE10_PROTO void* fn_80081050(void*, p32arg);
#else
void* fn_80081194(void*, int);
void* fn_80081050(void*, int);
#endif
struct A44 { u8 p[0x44]; f32 a44; };
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; A44* a40; };
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_8038F7BC[];
#else
void fn_8021C1EC(void*);
void fn_8021C1B0(void*);
/* The process script: command words, some followed by an argument. */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
static void* lbl_8038F7BC[9] = {
    (void*)0x2003, (void*)"FlipForgeCardProc", /* name */
    (void*)0x2005, (void*)fn_8021C1EC,         /* called every frame: the card's angle */
    (void*)0x2004, (void*)fn_8021C1B0,         /* called when it ends: the final angle */
    (void*)0x100A,                             /* sleep */
    (void*)0x100B,                             /* stay */
    0,
};
#pragma pop
#endif
void fn_8021C278(u8* t, s8 k, int n, void* par, int mode) {
    S44* o;
    if (mode != 0) {
        o = (S44*)fn_80081194(lbl_8038F7BC, (int)par);
    } else {
        o = (S44*)fn_80081050(lbl_8038F7BC, (int)par);
    }
    o->a30 = k;
    n = n > 0 ? n : *(s16*)(t + 0x28);
    o->a34 = n;
    f32 v; v=*(f32*)(t + 0x44); o->a38=v; v=*(f32*)(t + 0x44); o->a3c=180.0f+v;
    *(u8**)&o->a40 = t;
    o->a28 = n;
}
}
