#include "game/rE_800E5DE4/onbtwin.h"
/* The HP gauge windows of the units: the process that owns them (E_OnBtWindow) and the end of the HP change
 * (E_OnBtVary). The strings are the unit's pool (lbl_80367458) and, before it, the names of the processes. */
#pragma pool_strings on
#pragma readonly_strings on

void fn_800EF6F0(void* p) {
    fn_800EF25C(p);
}

void fn_800EF9B4(OnBtWindow* q) {
    int i;
    /* walking pointer: the original's induction variable lives in r30 */
    OnBtWindow* r = q;
    for (i = 0; i < 2; i++) {
        if (r->win[0]) {
            fn_80081A90(r->win[0]);
        }
        r = (OnBtWindow*)((u8*)r + 4);
    }
    fn_8001D424(q->cms);
    q->cms = NULL;
}

void fn_800EFA24(OnBtWindow* q) {
    s32 a;
    if (++q->timer == 8) {
        q->timer = 8;
        fn_80083B78(q);
    }
    a = fn_8001EF30(0.0f, 255.0f, 8.0f, q->timer);
    if (q->win[0]) {
        q->win[0]->alpha = a;
    }
    if (q->win[1]) {
        q->win[1]->alpha = a;
    }
}

void fn_800EFAC8(OnBtWindow* q) {
    s32 a;
    if (++q->timer == 0x10) {
        q->timer = 0x10;
        fn_80083B78(q);
    }
    a = fn_8001EF30(255.0f, 0.0f, 16.0f, q->timer);
    if (q->win[0]) {
        q->win[0]->alpha = a;
    }
    if (q->win[1]) {
        q->win[1]->alpha = a;
    }
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
void* lbl_80384EE8[12] = {
    (void*)0x2003, (void*)"E_OnBtWindow",
    (void*)0x2004, (void*)fn_800EF9B4,
    (void*)0x100A,
    (void*)0x201A, (void*)fn_800EFA24, /* appears */
    (void*)0x100B,                     /* stays until fn_800EFBCC sends it to label 0 */
    (void*)0x1001,
    (void*)0x201A, (void*)fn_800EFAC8, /* disappears */
    0,
};
#pragma pop
#endif

/* Opens the HP gauge window for one or two units. */
void fn_800EFB6C(Handle* a, Handle* b, void* parent, int mode) {
    fn_800EF6F4(fn_80081050(lbl_80384EE8, parent), a, b, mode);
}

void fn_800EFBCC(void) {
    OnBtWindow* q = fn_80083B84(lbl_80384EE8);
    if (q) {
        fn_80083DC4(q, 0);
    }
}

BOOL fn_800EFC04(void) {
    return fn_80083B84(lbl_80384EE8) != NULL;
}

static inline OnBtWin* OnBtWindow_Find(OnBtWindow* q, Handle* h) {
    if (q->h[0] == h && q->win[0]) {
        return q->win[0];
    }
    if (q->h[1] == h && q->win[1]) {
        return q->win[1];
    }
    return NULL;
}

/* Shakes the gauge window of a unit. */
void fn_800EFC38(Handle* h) {
    OnBtWindow* q = fn_80083B84(lbl_80384EE8);
    if (q) {
        OnBtWin* c = OnBtWindow_Find(q, h);
        if (c) {
            c->amp = 2;
            c->dur = 0xF;
            c->t = 0;
            c->side = 0;
        }
    }
}

/* Shakes only the HP number. */
void fn_800EFCD4(Handle* h) {
    OnBtWindow* q = fn_80083B84(lbl_80384EE8);
    if (q) {
        OnBtWin* c = OnBtWindow_Find(q, h);
        if (c) {
            c->amp = 2;
            c->dur = 0xF;
            c->t = 0;
            c->side = 1;
        }
    }
}

void fn_800EFD74(OnBtVary* g) {
    g->h->unk6 = g->to;
    fn_800D5AF0(g->h);
}

int fn_800EFE88(OnBtVary* g, Handle* key) {
    if (g->h == key) {
        fn_80081A90(g);
    }
    return 0;
}

BOOL fn_800EFFE8(void) {
    return fn_80083B84(lbl_80384F18) != NULL;
}

void fn_800F001C(void) {
    fn_8023F1A0("window/onbtlwin.cms", 0);
}
