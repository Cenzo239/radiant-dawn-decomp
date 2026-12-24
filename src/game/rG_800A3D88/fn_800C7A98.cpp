/* Round 23 (r23b), exact: fn_800C7A98. From equiv/fn_800C7A98.cpp with the `sDel[i] = 2;` store moved one statement
   later (found by a statement-move search). Check with --symbol-map fn_800C7A98.symbols.json (copy of fn_800C7850's). */
/* Uses the four pooled file statics of facecache.h (same translation unit as fn_800C7850 in the original; base ...bss.0 = lbl_803E7200,
   check_regs.py cannot verify that one reference, check_func.py --symbol-map ../fn_800C7850.symbols.json does). */
#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/facecache.h"

// The face resource cache (facecache.h): one user less of a face.

#pragma auto_inline off
#pragma use_lmw_stmw off

extern "C" {

void* fn_800C3FD0(void*);

void fn_800C7A98(void* name) {
    void* k = fn_800C3FD0(name);
    for (int i = 0; i < 8; i++) {
        if (k == sKey[i]) {
            sRef[i]--;
            sDel[i] = 2;
            return;
        }
    }
}
}
