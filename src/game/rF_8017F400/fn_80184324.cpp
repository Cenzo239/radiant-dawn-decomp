/* Exact (round m31): fn_80184324, gmap destroy: ends the gmap's process, frees the active gmap of
   its slot and clears the slot. Replaces wip/fn_80184324.cpp (14 words): the index is an int, and the
   last store addresses the slot by byte offset, which keeps CW from carrying idx*4 across the call. */
#include "game/rF_8017F400/u_801813D0.h"
extern "C" {
extern void fn_80081A90(void* proc);
extern void fn_80078E24(void* p);
void fn_80184324(GMap* g)
{
    fn_80081A90(g->proc);
    int idx = g->idx;
    if (lbl_804CB908[idx] != NULL) {
        fn_80078E24(lbl_804CB908[idx]);
        lbl_804CB908[g->idx] = NULL;
        *(GMap**)((u8*)lbl_804CB908 + idx * 4) = NULL;
    }
}
}
