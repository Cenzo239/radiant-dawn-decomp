/* fn_8007A1CC: open the save file and start the asynchronous read (process callback).
 * `busy` is volatile: the read callback fn_80079D90 clears it. That also gives the original's
 * argument order for the read call. */
#include "game/rJ_800799AC/mcard.h"

#pragma pool_strings on
#pragma readonly_strings on /* the string pool is .rodata */

extern "C" {

void fn_80083DC4(Proc* p, int label);
void fn_80081A90(Proc* p);
int fn_80079BE4(int fd, const char* name, void* out);
int fn_802F531C(void* block, void* data, int size, int offset, void (*cb)(int)); /* CARDReadAsync */
void fn_80079D90(int);

static inline BOOL checkError(Proc* p) {
    if (lbl_803CD8E0.result < 0) {
        fn_80083DC4(p, 0x63);
        lbl_803CD8E0.busy = 0;
        return 1;
    }
    return 0;
}

/* Scaffolding for this file on its own: the strings of fn_80079BE4 (fn_800799AC.cpp) come first in the pool. */
static void StringPool(const char** p) {
    p[0] = "GFEE";
    p[1] = "01";
}

void fn_8007A1CC(Proc* p) {
    if (checkError(p)) {
        return;
    }
    lbl_803CD8E0.result = fn_80079BE4(lbl_803CD8E0.fd, "FIREEMBLEM8J", lbl_803CD8E0.cmdBlock);
    switch (lbl_803CD8E0.result) {
    case -4:
        fn_80081A90(p);
        break;
    default:
        lbl_803CD8E0.dirOpen = 1;
        lbl_803CD8E0.busy = 1;
        lbl_803CD8E0.result = fn_802F531C(lbl_803CD8E0.cmdBlock, lbl_803CD8E0.data, 0x26000, 0, fn_80079D90);
        if (lbl_803CD8E0.result < 0) {
            fn_80083DC4(p, 0x63);
            lbl_803CD8E0.busy = 0;
        }
        break;
    }
}
}
