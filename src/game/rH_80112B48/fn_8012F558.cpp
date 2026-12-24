/* Map camera object (global at lbl_804CB81C), 8012F558..8012FF30. */
#include "game/rH_80112B48/mapcam.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_804CB820;
extern u8 lbl_804CB838;
extern u8 lbl_804CB818;
extern u8 lbl_804CB819;
extern u8 lbl_804CA718;
extern u8 lbl_803CAB38[];
extern MapCam* lbl_804CB81C;
extern MapView* fn_8000F470(void);
extern void fn_8012F800(MapCam*);

/* The camera's Init has its place here in the original file: fn_8012FA44 is the only caller and
   inlines it (see there), so the linker drops this copy, but its 40.0f is in the literal pool,
   ahead of fn_8012F558's 1.0f. */
#pragma push
#pragma force_active off
static void CamInit(MapCam* c) {
    c->mode = 0;
    c->view = fn_8000F470();
    c->a.x = c->b.x = 0.0f;
    c->a.y = c->b.y = 40.0f;
    c->a.z = c->b.z = c->v4(c->mode);
    lbl_804CB818 = 0;
    lbl_804CB819 = 0;
    c->tgt.x = c->cur.x = c->v50.x = 0.0f;
    c->tgt.y = c->cur.y = c->v50.y = 0.0f;
    c->tgt.z = c->cur.z = c->v50.z = 0.0f;
    c->mx.x = c->mn.x = -1000.0f;
    c->col.x = 0.0f;
    c->col.y = 0.0f;
    c->col.z = 0.0f;
    c->v68 = 1.0f;
}
#pragma pop

void fn_8012F558(MapCam* c) {
    c->mn.x = -1000.0f;
    c->mx.x = -1000.0f;
    c->col.x = 0.0f;
    c->col.y = 0.0f;
    c->col.z = 0.0f;
    c->v68 = 1.0f;
}

void fn_8012F580(MapCam* c, f32 v) {
    c->a.z = v;
    c->b.z = v;
}

void fn_8012F58C(MapCam* c) {
    if (c->a.z < 18.5f) {
        c->mode = 0;
    } else if (c->a.z > 23.5f) {
        c->mode = 2;
    } else {
        c->mode = 1;
    }
}

void fn_8012F610(MapCam* c, Vec* v) {
    f32 z; f32 y; f32 x; x = v->x; y = v->y; z = v->z; c->col.x = x; c->col.y = y; c->col.z = z;
}

void fn_8012F62C(MapCam* c) {
    f32 k = 0.0f;
    c->col.x = k;
    c->col.y = k;
    c->col.z = k;
}

u8 fn_8012FA3C(void) {
    return lbl_804CB820;
}

void fn_8012FC4C(void) {
    if ((lbl_804CB838 & 4) == 0) {
        lbl_804CB81C->v5();
        fn_8012F800(lbl_804CB81C);
    }
}

void fn_8012FC90(void) {
    lbl_804CA718 = lbl_804CB818;
}

void fn_8012FC9C(void) {
    lbl_804CB818 = lbl_804CA718;
    lbl_804CA718 = 0xff;
}

void fn_8012FCB0(void) {
    lbl_804CB818++;
}

void fn_8012FCC0(void) {
    lbl_804CB818--;
}

MapCam* fn_8012FCD0(void) {
    return lbl_804CB81C;
}

static inline void CamSync(MapCam* c) {
    if ((lbl_804CB838 & 8) == 0) {
        c->tgt.x = *(f32*)(lbl_803CAB38 + 0x93c);
        c->tgt.y = *(f32*)(lbl_803CAB38 + 0x940);
        c->tgt.z = *(f32*)(lbl_803CAB38 + 0x94c);
    }
}

BOOL fn_8012FCD8(int k) {
    MapCam* c = lbl_804CB81C;
    f32 t;
    if (c == 0) {
        return 0;
    }
    if (lbl_804CB820 == 0) {
        CamSync(c);
    }
    c = lbl_804CB81C;
    t = 1.0f;
    if (k) {
        t = 0.1f;
    }
    if ((f32)__fabs((f64)(c->tgt.x - c->cur.x)) > t) {
        return 1;
    }
    return (f32)__fabs((f64)(c->tgt.y - c->cur.y)) > t;
}

void fn_8012FED4(void) {
    MapCam* c = lbl_804CB81C;
    if (c) {
        CamSync(c);
        c->cur.x = c->tgt.x;
        c->cur.y = c->tgt.y;
        c->cur.z = c->tgt.z;
        fn_8012F800(lbl_804CB81C);
    }
}

void fn_8012FF30(void) {
    MapCam* c = lbl_804CB81C;
    if (c) {
        CamSync(c);
        c->cur.x = c->tgt.x;
        c->cur.y = c->tgt.y;
        c->cur.z = c->tgt.z;
        fn_8012F800(lbl_804CB81C);
    }
    c = lbl_804CB81C;
    if (c) {
        c->b.x = c->a.x;
        c->b.y = c->a.y;
        c->b.z = c->a.z;
        fn_8012F800(lbl_804CB81C);
    }
}

}
