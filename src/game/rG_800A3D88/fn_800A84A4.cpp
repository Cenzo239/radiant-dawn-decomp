/* fn_800A84A4: exact (round m34). Find69C_w is a wrapper that only sets the stack slot order. */
#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800A64AC.h"

// A setting of the battle data file (FE10BSetup) by its name; an unknown name gives 0.
extern "C" {
int fn_80109A2C(u8**); /* reads one number of a table header; the first is the entry count */
int fn_80291188(const char*, const char*); /* strcmp */

static inline u16 Count(u8* tbl) {
    u8* r = tbl;
    u16 n = fn_80109A2C(&r);
    fn_80109A2C(&r);
    return n;
}

static inline u8* Data(u8* tbl) {
    u8* r = tbl;
    fn_80109A2C(&r);
    fn_80109A2C(&r);
    return r;
}

struct Entry8 {
    const char* name;
    s32 v; /* 16 fraction bits */
};

static inline Entry8* At69C(int i) {
    if (i < 0) {
        return NULL;
    }
    return (Entry8*)Data(lbl_804CB69C) + i;
}

/* The index by name, with the result in the caller's own local: an own local is coloured after the inline locals
   (walker, count); an int-returning form gives a result defined by constants, which is coloured first. */
static inline void Find69C(const char* name, int& i) {
    if (name == NULL) {
        i = 0;
        return;
    }
    int n = Count(lbl_804CB69C);
    Entry8* e = (Entry8*)Data(lbl_804CB69C);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(name, e->name) == 0) {
            int r = i;
            i = r;
            return;
        }
    }
    i = -1;
}
static inline void Find69C_w(const char* name, int& i) { Find69C(name, i); }
f32 fn_800A84A4(const char* name) {
    int i;
    Find69C_w(name, i);
    Entry8* p = At69C(i);
    if (p != NULL) {
        return p->v / 65536.0f;
    }
    return 0.0f;
}
}
