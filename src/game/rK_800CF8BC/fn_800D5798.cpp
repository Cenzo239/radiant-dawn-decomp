/* Menu item list build, split from fn_800D4528.cpp. The inline wrapper exists only to rank the parameters below the locals. */
#include "game/rK_800CF8BC/menucore.h"

#pragma use_lmw_stmw on

extern "C" {
u8 fn_80085ECC(ItemProc*);
void* fn_80081050(void*, void*);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_80383F10[5] = {
    (void*)0x2003, (void*)"E_MenuItem",
    (void*)0x1006,
    (void*)0x100B,
    0
};
#pragma pop
#endif

static inline void fn_800D5798_i(MenuProc* p, MenuDef* m) {

    int i;
    int y;
    y = 0;
    i = 0;
    p->n = y;
    p->cur = -1;
    for (;;) {
        MenuItem* it = m->v44(i);
        int st;
        if (it == 0) {
            break;
        }
        st = it->v28(it, i);
        if ((u8)st != 3) {
            ItemProc* q;
            if ((u8)st == 1) {
                if (p->cur < 0) {
                    p->cur = p->n;
                }
                st = 0;
            }
            q = (ItemProc*)fn_80081050(lbl_80383F10, p);
            q->item = it;
            q->idx = i;
            q->vis = p->n;
            q->state = st;
            q->x = m->v48();
            q->y = y + m->v4C();
            q->o3C = 0;
            y += m->v5C();
            p->items[p->n++] = fn_80085ECC(q);
        }
        i++;
    }
    if (p->cur < 0) {
        p->cur = 0;
    }
}
void fn_800D5798(MenuProc* p, MenuDef* m) { fn_800D5798_i(p, m); }
}
