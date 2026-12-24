/* fn_800C3974: exact (round 25). From equiv/fn_800C3974.cpp with the walk to the last file written as an inline tailF2() returning it, which ranks f above the inlined UnregCmds counter. */
#include "game/rG_800A3D88/cmb.h"

// Event script containers (cmb.h): take the last loaded file off the list, with its commands and its script variables.

#pragma auto_inline off

extern "C" {

void fn_80077174(const char*);
#if TARGET_PC
FE10_PROTO void fn_8023F1A8(ptr32<const void>);
#else
void fn_8023F1A8(void*);
#endif

static inline void UnregCmds(CmbFile* f) {
    for (int i = 0;; i++) {
        CmbCmd* c = f->cmds[i];
        if (c == NULL) {
            break;
        }
        if (c->name != NULL) {
            fn_80077174(c->name);
        }
    }
}

static inline CmbFile* tailF2(CmbFile* f) { CmbFile* n; while ((n = f->next) != NULL) { f = n; } return f; }
BOOL fn_800C3974() {
    lbl_804CB6B8 = 0;
    CmbFile* f = tailF2(lbl_804CB6A0);
    if (f == NULL) {
        lbl_804CB6B8 = 1;
        return 0;
    }
    lbl_804CB6A6 -= f->m22;
    UnregCmds(f);
    CmbFile* h = lbl_804CB6A0;
    if (h != f) {
        CmbFile* m;
        while ((m = h->next) != f) {
            h = m;
        }
        h->next = NULL;
    }
    fn_8023F1A8(f);
    return 1;
}

} // extern "C"
