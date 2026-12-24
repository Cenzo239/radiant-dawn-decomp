/* End of the talk window's original file: its static initialiser and the small inline functions the compiler wrote out
 * behind it. */
#include "game/rL_80133EB4/u_80148604.h"
#pragma auto_inline off

extern "C" {

extern void __register_global_object(void* object, void* dtor, void* record);
extern void fn_80079210(void*);  /* operator delete */
extern void fn_8008319C(void*);

/* The conversation as its destructor sees it: only the text has something to free */
struct TalkText {
    void* proc;
    u32 isLong : 1;  /* the text has a buffer of its own */
    u32 cap : 31;
    u32 len;
    void* data;
};
TalkText* fn_8014C9F8(TalkText* t, int del);

/* static initialiser: the flags, the empty text and the registration of the conversation's destructor */
void fn_8014C9C8(void) {
    lbl_804CB878.f = 0;
    lbl_804181AC.str0 = 0;
    lbl_804181AC.str1 = 0;
    lbl_804181AC.strp = 0;
    __register_global_object(&lbl_804181AC, (void*)fn_8014C9F8, &lbl_804181A0);
}

TalkText* fn_8014C9F8(TalkText* t, int del) {
    if (t != NULL) {
        if ((u8*)t + 4 != NULL && t->isLong) {
            fn_80079210(t->data);
        }
        if (del > 0) {
            fn_80079210(t);
        }
    }
    return t;
}

/* flag words: clear, test, set, toggle */
void fn_8014CA64(u32* p, u32 m) { *p &= ~m; }
u32 fn_8014CA74(u32* p, u32 m) { return *p & m; }
void fn_8014CA80(u32* p, u32 m) { *p |= m; }
void fn_8014CA90(u32* p, u32 m) { *p ^= m; }
/* flags of a face: clear, set */
void fn_8014CAA0(u8* p, u32 m) { *(u32*)(p + 0x48) &= ~m; }
void fn_8014CAB0(u8* p, u32 m) { *(u32*)(p + 0x48) |= m; }
void fn_8014CAC0(void* p) { fn_8008319C(p); }
void fn_8014CAC4(u8* p, u8 v) { p[0x64] = v; }
void fn_8014CACC(u8* p) { p[0x57] = 1; }
void fn_8014CAD8(u8* p) { p[0x57] = 0; }
/* milliseconds per frame */
f32 fn_8014CAE4(void) { return 16.666666f; }

} /* extern "C" */
