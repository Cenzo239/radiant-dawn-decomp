/* fn_80079D90: callback of the memory card operations, stores the result and clears `busy`.
 * Round 23 (r23b), exact: the store to the volatile flag moves the lr reload (lwz r0,0x14) before lwz r31 as in the
 * original. The other functions of the reader are in fn_800799AC.cpp. */
#include "game/rJ_800799AC/mcard.h"

extern "C" {

int fn_802F1C8C(int fd); /* CARDGetResultCode */

void fn_80079D90(int) {
    lbl_803CD8E0.result = fn_802F1C8C(lbl_803CD8E0.fd);
    lbl_803CD8E0.busy = 0;
}

}
