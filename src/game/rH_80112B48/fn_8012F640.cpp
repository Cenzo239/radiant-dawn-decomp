/* Map camera smoothing toward its target, 8012F640. */
#include "game/rH_80112B48/mapcam.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_804CB838;
extern u8 lbl_804CB818;
extern u8 lbl_804CB819;
extern u8 lbl_803CAB38[];
struct Fl { u8 pad[0x93c]; f32 x; f32 y; u8 pad2[8]; f32 z; };
void fn_8012F640(MapCam* c) {
    f32 kxy, kz;
    c->v68 = (7.0f * c->v68 + 1.0f) / 8.0f;
    if ((lbl_804CB838 & 8) == 0) {
        Fl* f = (Fl*)lbl_803CAB38;
        c->tgt.x = f->x;
        c->tgt.y = f->y;
        c->tgt.z = f->z;
    }
    kxy = c->v68;
    kz = kxy;
    {
    Vec t = c->tgt;
    Vec p = c->cur;
    switch (lbl_804CB819) {
    case 0:
        kxy *= 13.0f;
        kz *= 23.0f;
        break;
    case 1:
        kxy *= 9.0f;
        kz *= 17.0f;
        break;
    case 2:
        kxy *= 6.0f;
        kz *= 11.0f;
        break;
    }
    c->cur.x = (p.x * kxy + t.x) / (1.0f + kxy);
    c->cur.y = (p.y * kxy + t.y) / (1.0f + kxy);
    c->cur.z = (p.z * kz + t.z) / (1.0f + kz);
    }
    if (lbl_804CB818 == 0) {
        c->v3();
    }
    {
    f32 q = 7.0f * c->v68;
    c->b.z = (c->b.z * q + c->a.z) / (1.0f + q);
    c->b.x = (c->b.x * q + c->a.x) / (1.0f + q);
    c->b.y = (c->b.y * q + c->a.y) / (1.0f + q);
    }
}
}
