#include "game/rE_800E5DE4/evproc.h"
#pragma auto_inline off

typedef struct MObj { u8 pad[0x10]; u8* tbl; } MObj;
/* evproc.h declares fn_800F1490 with the u8 of its definition; the call below tests the whole register. */
typedef int (*RowGet)(MObj* o, int i, int j);

#pragma auto_inline on
#pragma push
#pragma inline_depth(3)
int fn_800F130C(MObj* o, int i, int j);
/* The original is one recursive function, inlined into itself to depth 3 together with fn_800F1490; at that
   depth both stay calls. The inlined copy of fn_800F1490 has its own name (MObj_b18) and the levels are
   written out: only the innermost one calls the two functions. */
static inline int MObj_b18(MObj* o, int i, int j) {
    return (o->tbl + i * 0x30)[j + 0x18];
}
static inline int Any3(MObj* o, int i, int j) {
    if (j < 0) {
        int k;
        for (k = 0; k < 0x30; k++) {
            if (fn_800F130C(o, i, k)) return 1;
        }
    } else {
        if (((RowGet)fn_800F1490)(o, i, j)) return 1;
    }
    return 0;
}
static inline int Any2(MObj* o, int i, int j) {
    if (j < 0) {
        int k;
        for (k = 0; k < 0x30; k++) {
            if (Any3(o, i, k)) return 1;
        }
    } else {
        if (MObj_b18(o, i, j)) return 1;
    }
    return 0;
}
static inline int Any1(MObj* o, int i, int j) {
    if (j < 0) {
        int k;
        for (k = 0; k < 0x30; k++) {
            if (Any2(o, i, k)) return 1;
        }
    } else {
        if (MObj_b18(o, i, j)) return 1;
    }
    return 0;
}
#pragma use_lmw_stmw on
int fn_800F130C(MObj* o, int i, int j) {
    if (j < 0) {
        int k;
        for (k = 0; k < 0x30; k++) {
            if (Any1(o, i, k)) return 1;
        }
    } else {
        if (MObj_b18(o, i, j)) return 1;
    }
    return 0;
}
#pragma use_lmw_stmw off
#pragma pop
#pragma auto_inline off

