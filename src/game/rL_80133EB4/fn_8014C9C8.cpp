/* Tail of the talk unit 80148604-8014CAEC: its static initialiser and the inline functions the compiler put behind
   it (the destructor of the static text block, bit-flag helpers, small accessors). fn_8014CAE4's constant ends the
   constant pool that fn_80148604 starts, so all of this is one object with the functions before it. */
#include "game/rL_80133EB4/types.h"
#pragma auto_inline off

struct Blk {
    u32 a;
    u32 owned : 1;
    u32 b : 31;
    u32 c;
    void* d;
};

extern "C" {

extern u32 lbl_804CB878;     /* talk state flags */
extern u8 lbl_804181A0[0xC]; /* destructor chain entry */
extern Blk lbl_804181AC;     /* first of the unit's static objects */

void __register_global_object(void* object, void* destructor, void* chain);
void fn_80079210(void*);     /* free */
void fn_8008319C(void* p);   /* clear blocking */
Blk* fn_8014C9F8(Blk* p, int del);

void fn_8014C9C8(void) {
    lbl_804CB878 = 0;
    ((u32*)&lbl_804181AC)[1] = 0;
    lbl_804181AC.c = 0;
    lbl_804181AC.d = NULL;
    __register_global_object(&lbl_804181AC, (void*)fn_8014C9F8, lbl_804181A0);
}

Blk* fn_8014C9F8(Blk* p, int del) {
    if (p != NULL) {
        if ((u8*)p + 4 != NULL && p->owned) {
            fn_80079210(p->d);
        }
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void fn_8014CA64(u32* p, u32 m) { *p &= ~m; }
u32 fn_8014CA74(u32* p, u32 m) { return *p & m; }
void fn_8014CA80(u32* p, u32 m) { *p |= m; }
void fn_8014CA90(u32* p, u32 m) { *p ^= m; }
void fn_8014CAA0(u8* p, u32 m) { *(u32*)(p + 0x48) &= ~m; }
void fn_8014CAB0(u8* p, u32 m) { *(u32*)(p + 0x48) |= m; }
void fn_8014CAC0(void* p) { fn_8008319C(p); }
void fn_8014CAC4(u8* p, u8 v) { p[0x64] = v; }
void fn_8014CACC(u8* p) { p[0x57] = 1; }
void fn_8014CAD8(u8* p) { p[0x57] = 0; }
f32 fn_8014CAE4(void) { return 16.666666f; }

}
