#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
typedef struct Pair { const char* name; int v; } Pair;
typedef struct Ent { const char* name; const char* x4; int x8; } Ent;
typedef struct MObj { u8 pad[0x10]; u8* tbl; } MObj;
extern char lbl_803E8F98[];
extern "C" {
extern u8 lbl_803674B4[];
extern void* lbl_804CB7C4;
extern void* lbl_804CB7C0;
extern u32 fn_80109A2C(void**);
extern int fn_80291188(const char*, const char*);
int fn_800F130C(MObj* o, int i, int j);
int fn_80290DDC(char*, const char*, ...);
u32 fn_8023F9F4(char*);
#pragma use_lmw_stmw on
/* The strings are in the original file's string pool, lbl_803674B4, which lies outside this link unit (literals
   here would start a pool of their own, at other offsets). */
#define STR(off) ((const char*)lbl_803674B4 + (off))
#define STR_NONE STR(0x4A0)     /* "\x82\xc8\x82\xb5" (none) */
#define STR_OFF STR(0x4A5)      /* "OFF" */
#define STR_BAREHAND STR(0x4C6) /* "\x91f\x8e\xe8" (bare hands) */
#define STR_YMU STR(0x52A)      /* "ymu/" */
#define STR_WAIT STR(0x564)     /* "\x91\xd2\x8b@" (idle) */
#define STR_HIT STR(0x569)      /* "\x91\xcc\x93\x96\x82\xbd\x82\xe8" (tackle) */
#define STR_GA STR(0x572)       /* "%s%s/%s_%d.ga" */

#pragma inline_max_size(2000)
#pragma inline_depth(10)
static inline int Spec(const char* s) {
    if (fn_80291188(STR_NONE, s) == 0) return -1;
    return -(int)!fn_80291188(STR_OFF, s);
}
static inline int Lookup(const char*& s, const char* s0, int& n, Pair*& t, int& i) {
    void* b = lbl_804CB7C4;
    s = s0;
    n = (u16)fn_80109A2C(&b);
    fn_80109A2C(&b);
    t = (Pair*)b;
    for (i = 0; i < n; i++, t++) {
        if (fn_80291188(t->name, s) == 0) return i;
    }
    return Spec(s);
}
static inline int Find(const char*& s, const char* s0, int& n, Ent*& t, int& i) {
    void* b = lbl_804CB7C0;
    s = s0;
    n = (u16)fn_80109A2C(&b);
    fn_80109A2C(&b);
    t = (Ent*)b;
    for (i = 0; i < n; i++, t++) {
        if (fn_80291188(t->name, s) == 0) return i;
    }
    return -1;
}
static inline int H3(MObj* o, int i, int j, int& m, int& k) {
    if (j < 0) {
        for (k = 0; k < 0x30; k++) {
            if (fn_800F130C(o, i, k)) return 1;
        }
    } else {
        if ((o->tbl + (j + m))[0x18]) return 1;
    }
    return 0;
}
static inline int H2(MObj* o, int i, int j, int& m, int& k, int& k2) {
    if (j < 0) {
        for (k = 0; k < 0x30; k++) {
            if (H3(o, i, k, m, k2)) return 1;
        }
    } else {
        if ((o->tbl + (j + m))[0x18]) return 1;
    }
    return 0;
}
static inline int H1(MObj* o, int i, int j, int& m, int& k, int& k2, int& k3) {
    if (j < 0) {
        for (k = 0; k < 0x30; k++) {
            if (H2(o, i, k, m, k2, k3)) return 1;
        }
    } else {
        if ((o->tbl + (j + m))[0x18]) return 1;
    }
    return 0;
}
static inline int H0(MObj* o, int i, int j, int& m, int& k, int& k2, int& k3, int& k4) {
    if (j < 0) {
        m = i * 0x30;
        for (k = 0; k < 0x30; k++) {
            if (H1(o, i, k, m, k2, k3, k4)) return 1;
        }
    } else {
        m = i * 0x30;
        if ((o->tbl + m)[j + 0x18]) return 1;
    }
    return 0;
}
static inline void Last(MObj* o, int m, int j, int& v) {
    v = (o->tbl + m)[j + 0x18];
    void* b = lbl_804CB7C0;
    fn_80109A2C(&b);
    fn_80109A2C(&b);
    fn_80290DDC(lbl_803E8F98, STR_GA, STR_YMU, *(const char**)o->tbl, ((Ent*)b)[j].x4, v);
}
const char* fn_800F0CBC(MObj* o, int i, int j) {
    /*P*/
    int a4;
    int a3;
    int a2;
    int a1;
    int b4;
    int b3;
    int b2;
    int b1;
    int c4;
    int c3;
    int c2;
    int c1;
    int v;
    int m;
    int m2;
    const char* s1;
    int n1;
    Ent* t1;
    int i1;
    const char* s2;
    int n2;
    Pair* t2;
    int i2;
    const char* s3;
    int n3;
    Ent* t3;
    int i3;
    const char* s4;
    int n4;
    Ent* t4;
    int i4;
/*E*/
    if (!H0(o, i, -1, m, a1, a2, a3, a4)) {
        j = Find(s1, STR_WAIT, n1, t1, i1);
        i = Lookup(s2, STR_BAREHAND, n2, t2, i2);
    }
    if (!H0(o, i, j, m2, b1, b2, b3, b4)) {
        j = Find(s3, STR_HIT, n3, t3, i3);
        if (!H0(o, i, j, m2, c1, c2, c3, c4)) {
            j = Find(s4, STR_WAIT, n4, t4, i4);
        }
    }
    Last(o, m2, j, v);
    if (fn_8023F9F4(lbl_803E8F98) == 0x40000) return 0;
    return lbl_803E8F98;
}
}
