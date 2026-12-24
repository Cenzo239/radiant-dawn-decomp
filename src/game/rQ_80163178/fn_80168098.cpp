/* fn_80168098: AI: collect the units that act this phase into the order list (names guessed); returns their number.
 * Shape: the locals in the order m, nx, n, v, off, c. */
#include "game/rQ_80163178/common.h"

extern "C" {
extern Side* lbl_804CB814; /* the units of each army */
extern u8 lbl_803CAB38[];  /* 0x11: the army whose turn it is */
int fn_8010931C(void*);
int fn_8016D0B0(Unit*);
u8 fn_80106E30(void*);
int fn_80167F5C(Unit* u);

int fn_80168098(void) {
    Map* m = &lbl_803EC898;
    Unit* nx;
    int n = 0;
    Unit* v;
    int off = 0;
    AiCfg* c = &lbl_804183F0;
    for (v = lbl_804CB814[lbl_803CAB38[0x11]].head; v; v = nx) {
        nx = v->next;
        if (!MapOutU(m, v) && !fn_8010931C((u8*)v + 0x110) && !(v->flags10C & 0x9D) && (!fn_8016D0B0(v) || fn_80106E30(v->ai))) {
            *(int*)((u8*)v + 0x3AC) = fn_80167F5C(v);
            *(Unit**)((u8*)c->order + off) = v;
            n++;
            off = off + sizeof(Unit*);
        }
    }
    return n;
}

}
