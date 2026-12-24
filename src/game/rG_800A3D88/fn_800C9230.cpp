/* Start of the pause process (E_Pause, fn_800C9718.cpp): fn_800C92CC copies the frame, fn_800C9230 freezes the others. */
#include "game/rG_800A3D88/types.h"
extern "C" {
struct P { void* vt; u8 pad[0x14]; u32 m18; u8 pad1c[0xF]; u8 m2b; };
void fn_800893C4(P*);
void fn_80083E20(void*);

struct Q { u8 pad[0x36]; s16 m36; };
void fn_800C91C8(P*);
void fn_800C9230(Q* p) { p->m36 = 0; fn_80083E20(fn_800C91C8); }

struct S92 { u8 pad[0x30]; u8 m30; u8 p31[3]; s16 m34; u8 p36[2]; f32 m38; f32 m3c; u8 p40[8]; void* m48; u8 m4c[8]; };
int fn_8030585C(int,int,int,int,int);
void* fn_80079958(int,int);
void DCInvalidateRange(void*,int);
void fn_80305A40(void*,void*,int,int,int,int,int,int);
void fn_80305C94(f32,f32,f32,void*,int,int,int,int,int);
#if TARGET_PC
FE10_PROTO void* fn_80081050(void*, p32arg);
#else
void* fn_80081050(void*,int);
#endif
extern u8 lbl_803829A0[];
void fn_800C92CC(S92* p) {
    int sz;
    p->m48 = 0;
    sz = fn_8030585C(0x260, 0x1C0, 4, 0, 0);
    if (p->m48 == 0) p->m48 = fn_80079958(sz, 0x40);
    DCInvalidateRange(p->m48, sz);
    fn_80305A40(p->m4c, p->m48, 0x260, 0x1C0, 4, 0, 0, 0);
    fn_80305C94(0.0f, 0.0f, 0.0f, p->m4c, 0, 0, 0, 0, 0);
    *(S92**)((u8*)fn_80081050(lbl_803829A0, 6) + 0x54) = p;
    p->m38 = 255.0f;
    p->m3c = 127.0f;
    p->m34 = 0;
    p->m30 = 0;
}
}
