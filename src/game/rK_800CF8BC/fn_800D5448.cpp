/* Menu create, split from fn_800D4528.cpp. */
#include "game/rK_800CF8BC/menucore.h"

#pragma use_lmw_stmw on

extern "C" {
ItemProc* fn_80085EF8(u8);
void fn_80253EE4(const char*, f32);
MenuProc* fn_800811E4(void*, void*);
void fn_800D5798(MenuProc*, MenuDef*);

static inline ItemProc* Cur(MenuProc* p) { return fn_80085EF8(p->items[p->cur]); }

static inline int MenuH(MenuDef* m, u8 n) {
    return m->v5C() * (s8)n + m->v4C(); //M
}

MenuProc* fn_800D5448(MenuDef* m, void* parent, int layer) {
    MenuProc* p = fn_800811E4(lbl_80383ED0, parent);
    if (layer) {
        p->layer = layer;
    }
    fn_800D5798(p, m);
    p->def = m;
    p->x = m->v60();
    p->y = m->v64();
    p->w = m->v50();
    if ((s16)m->v54() != 0) {
        p->h = m->v54();
    } else {
p->h = MenuH(m, p->n);
    }
    p->prev = p->cur;
    p->a38 = -1;
    p->curY = -1;
    p->vis = 1;
    m->v14(p);
    m->v1C(p);
    {
        ItemProc* it = Cur(p);
        Cur(p)->item->v44(p, it);
    }
    p->sleep = m->v68();
    p->state = 1;
    if (m->v74()) {
        fn_80253EE4(m->v74(), 0.0f);
    }
    if (m->v0C()) {
        p->cur = -1;
    }
    return p;
}
}
