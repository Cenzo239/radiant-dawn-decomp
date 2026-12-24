/* fn_800C4104: exact (round m2, agent m2-a). From wip/fn_800C4104_r20.cpp: the mode test is a switch with an empty `case -1` (mode -1 = keep flags); the extra case moves CW's switch pivot to 0, giving the original beq/bge/b/cmpwi 2 tree. */
#include "game/rG_800A3D88/face.h"

extern "C" {

int fn_8007E9BC(int);

// Puts a face on one of the places of lbl_803E50F0. m: mirroring, -1 as the face has it, 0 as the place says, 1 mirrored.
void fn_800C4104(Face* f, s8 k, s8 m, int w) {
    if (k >= 0 && k <= 9) {
        f->m43 = k;
        int x = lbl_803E50F0[k].x;
        if (w != 0) {
            if (x >= 1000) x = fn_8007E9BC(x - 1000) + 1000;
            else x = fn_8007E9BC(x);
        }
        f->x = x;
        f->y = lbl_803E50F0[k].y;
        f->flags &= ~1;
        switch (m) {
        case -1:
            break;
        case 0:
            f->flags |= lbl_803E50F0[k].flags;
            break;
        case 1:
            f->flags |= 1;
            break;
        }
    }
}

} // extern "C"
