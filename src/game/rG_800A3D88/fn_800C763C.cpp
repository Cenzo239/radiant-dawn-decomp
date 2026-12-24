/* fn_800C763C: exact (round m2, m2-b): from is stored first and re-read through p for the compare (no local). */
#include "game/rG_800A3D88/face.h"

extern "C" {

/* The process that changes the brightness of a face (script lbl_803828F8, fn_800C725C.cpp) */
struct DimP {
    u8 pad[0x30];
    int idx;
    int t;
    int n;
    int from;
    int to;
    int mode;
};

void fn_800C763C(DimP* p) {
    Face* f = lbl_803E50D0[p->idx];
    p->t = 0;
    p->from = f->m41;
    if (p->from < p->to) {
        p->mode = 0;
        return;
    }
    p->mode = 4;
}

} // extern "C"
