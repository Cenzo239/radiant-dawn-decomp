/* Is the map camera still moving, 8012FD80. */
#include "game/rH_80112B48/mapcam.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_804CB838;
extern u8 lbl_803CAB38[];
struct Fl { u8 pad[0x93c]; f32 x; f32 y; u8 pad2[8]; f32 z; };
static inline bool M1(MapCam*& c, int b) {
    c = lbl_804CB81C;
    if (c == 0) return false;
    if (lbl_804CB820 == 0 && (lbl_804CB838 & 8) == 0) {
        Fl* f = (Fl*)lbl_803CAB38;
        c->tgt.x = f->x;
        c->tgt.y = f->y;
        c->tgt.z = f->z;
    }
    c = lbl_804CB81C;
    {
    f32 e = 1.0f; if (b) e = 0.1f;
    if ((f32)__fabs(c->tgt.x - c->cur.x) > e) return true;
    return (f32)__fabs(c->tgt.y - c->cur.y) > e;
    }
}
static inline bool M2(MapCam* c, int b) {
    if (c == 0) return false;
    {
    f32 e = 10.0f; if (b) e = 1.0f;
    if ((f32)__fabs(c->a.x - c->b.x) > e) return true;
    if ((f32)__fabs(c->a.y - c->b.y) > e) return true;
    return (f32)__fabs(c->a.z - c->b.z) > e;
    }
}
static inline int F2(MapCam* c, int b) { if (M2(c, b) == true) return 1; return 0; }
static inline int F3(MapCam* c, int b) { if ((u32)M2(c, b) == 1) { return 1; } return 0; }
int fn_8012FD80(int b) {
    MapCam* c;
    if (M1(c, b) == 1) return 1; if (F3(c, b)) return 1; return 0;
}
}
