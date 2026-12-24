#include "game/rE_800E5DE4/onbtwin.h"
/* Sets up the HP gauge windows of one or two units (process E_OnBtWindow); each window is a process of its own
   (E_OnBtWinProc). */
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80367458) */
typedef struct UO { u8 pad[0x48B]; u8 b48B; } UO;
extern "C" {
extern Vec fn_800D5DC4(Handle*);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off /* the name stands by itself before the pool */
void* lbl_80384ED0[6] = {
    (void*)0x2003, (void*)"E_OnBtWinProc",
    (void*)0x100A,
    (void*)0x201A, (void*)fn_800EF6F0,
    0,
};
#pragma pop
#endif

static inline void SetP(OnBtWin* g, f32 x, f32 y) { g->x = x; g->y = y; }
void fn_800EF6F4(OnBtWindow* p, Handle* a, Handle* b, int mode) {
/*P*/
    int i;
    int cnt;
    int mn;
    int mx;
    int m2;
/*E*/
    m2 = mode;
    p->mode = mode;
    p->timer = 0;
    p->cms = fn_8001D3B4("window/onbtlwin.cms");
    p->win[0] = 0;
    p->win[1] = 0;
    p->h[0] = a;
    p->h[1] = b;
    mn = 10000;
    mx = -10000;
    cnt = 0;
    switch (m2) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (p->h[i]) {
                Vec v = fn_800D5DC4(p->h[i]);
                if (mn > v.y) mn = v.y;
                if (mx < v.y) mx = v.y;
                cnt++;
            }
        }
        p->y = mx + 0x30;
        if (p->y < 0xE0) p->y = 0xE0;
        if (p->y > 0x166) p->y = 0x166;
        break;
    case 2:
        p->y = 0xA0;
        break;
    case 3:
        p->y = 0x140;
        break;
    case 1:
        p->y = 0x28;
        break;
    }
    p->x[0] = 0xBC;
    p->x[1] = 0xBC;
    if (cnt == 2) {
        if (((UO*)a->obj)->b48B) {
            p->x[0] = 0x40;
            p->x[1] = 0x138;
        } else {
            p->x[0] = 0x138;
            p->x[1] = 0x40;
        }
    }
    for (i = 0; i < 2; i++) {
        if (p->h[i]) {
            OnBtWin* g = (OnBtWin*)fn_80081050(lbl_80384ED0, p);
            g->y = 0.0f;
            g->x = 0.0f;
            g->h = 0;
            g->cms = 0;
            g->alpha = 0;
            g->t = 0;
            g->dur = 0;
            g->amp = 0;
            g->side = 0;
            g->t2 = 0;
            g->dur2 = 0;
            g->wide = 0;
            p->win[i] = g;
            g->cms = p->cms;
            p->win[i]->h = p->h[i];
            SetP(p->win[i], p->x[i], p->y);
            p->win[i]->wide = 0;
        }
    }
}
}
