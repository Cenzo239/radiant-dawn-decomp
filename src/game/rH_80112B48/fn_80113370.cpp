/* The battle map: rebuild its unit grid; take its size and playable bounds from the map model, 80113370 and 8011337C. */
#include "game/rH_80112B48/map.h"
#pragma auto_inline off

extern "C" {

extern void fn_80114D00(Map*);
extern void fn_80114B44(Map*, int, int);
extern u8* fn_8013B9A8(void);
extern int fn_8013554C(u8*);
extern void fn_801379F8(u8*, int);
extern Map lbl_803EC898;

void fn_80113370(void) {
    fn_80114D00(&lbl_803EC898);
}

void fn_8011337C(Map* m) {
    u8* g = fn_8013B9A8();
    m->w = g[0x4c];
    m->h = g[0x4d];
    m->x0 = fn_8013554C(g);
    m->x1 = m->w - fn_8013554C(g);
    m->y0 = fn_8013554C(g);
    m->y1 = m->h - fn_8013554C(g);
    m->cur = m->cost;
    fn_80114B44(m, 0, 0);
    fn_801379F8(g, 1);
}

}
