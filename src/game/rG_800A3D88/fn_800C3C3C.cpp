/* fn_800C3C3C: round m1, exact (from equiv/fn_800C3C3C.cpp, regs 12 words: the free-slot search is an
   inline Find(base, n) with locals t, i, e). */
#include "game/rG_800A3D88/cmb.h"

// Event script containers (cmb.h): register a native command (name, function, number of arguments).

#pragma auto_inline off

extern "C" {

void fn_80076D48(const char*, CmbCmd*);

static inline CmbCmd* Find(CmbCmd* base, int n) {
    CmbCmd* t = base;
    int i;
    CmbCmd* e = NULL;
    for (i = 0; i < n; t = (CmbCmd*)((u8*)t + 16), i++) {
        if (t->name == NULL) {
            e = (CmbCmd*)((u8*)base + i * 16);
            break;
        }
    }
    return e;
}
BOOL fn_800C3C3C(const char* name, void* func, u8 nargs) {
    int n = lbl_804CB6AC;
    CmbCmd* e = Find(lbl_804CB6B0, n);
    s16 k = ++lbl_804CB6AE;
    if (e == NULL || k > n) {
        lbl_804CB6B8 = 9;
        return 0;
    }
    e->name = name;
    e->name2 = (const char*)func;
    e->file = NULL;
    e->md = nargs;
    e->mc = 0;
    fn_80076D48(name, e);
    return 1;
}

} // extern "C"
