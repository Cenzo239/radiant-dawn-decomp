/* Map camera view update, 8012F800. */
#include "game/rH_80112B48/mapcam.h"
#pragma auto_inline off
extern "C" {
extern void fn_8012F1F4(Vec*, const Vec*, f32);
struct W3 { u32 a, b, c; };
#define WC(d,s) *(W3*)&(d) = *(W3*)&(s)
extern void fn_80312654(void*, int, f32);
extern void fn_80312378(void*, void*, void*);
extern void fn_80312DB4(void*, void*, void*);
extern void fn_80313460(void*, void*, void*);
extern void fn_8000FA98(MapView*);
extern void fn_800106AC(int, void*, void*);
extern int fn_801D09F0(void);
extern void fn_8012F070(MapCam*);
static inline void Rot(MapCam* c, Vec* o) { Vec in = c->cur; fn_8012F1F4(o, &in, c->b.z); }
static inline void Tail(MapCam* c) { Vec t = c->view->d4; c->v50 = t; }
void fn_8012F800(MapCam* c) {
    u8 m1[0x30];
    u8 m2[0x30];
    u8 m3[0x30];
    Vec r;
    Vec o;
    {
    Rot(c, &o);
    {
    WC(r, o);
    c->view->e0.x = c->cur.x + r.x;
    c->view->e0.y = c->cur.y + r.y;
    c->view->e0.z = c->cur.z + r.z;
    }
    }
    c->view->v104 = c->b.z;
    c->view->v108 = c->b.x;
    c->view->v10c = c->b.y;
    c->view->ec.x = 0.0f;
    c->view->ec.y = -1.0f;
    c->view->ec.z = 0.0f;
    c->view->d4.x = 0.0f;
    c->view->d4.y = 0.0f;
    c->view->d4.z = -c->view->v104;
    c->view->f8 = c->col;
    fn_80312654(m1, 0x58, 0.017453292f * c->view->v10c);
    fn_80312654(m2, 0x5a, 0.017453292f * c->view->v108);
    fn_80312378(m2, m1, m3);
    fn_80312DB4(m3, &c->view->d4, &c->view->d4);
    fn_80312DB4(m3, &c->view->ec, &c->view->ec);
    fn_80313460(&c->view->d4, &c->view->e0, &c->view->d4);
    fn_8000FA98(c->view);
    fn_800106AC(1, (void*)fn_8012F070, c);
    c->clearOffset();
    if (fn_801D09F0()) {
        c->view->flags |= 4;
    } else {
        c->view->flags &= ~4;
    }
    {
    Tail(c);
    }
}
}
