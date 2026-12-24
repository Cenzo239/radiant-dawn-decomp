/* GameCam::control: zoom step from a button, turn by 45 degrees with a sound, pitch from the stick, fade from an axis. */
#include "game/rH_80112B48/campad.h"
#include "game/rH_80112B48/mapcam.h"
extern "C" {
struct Opt { u32 pad0 : 15; u32 b15 : 1; u32 b16 : 1; u32 pad1 : 15; };
extern u8 lbl_803CAB38[];
extern Opt* fn_80060728(void*);
extern void fn_8007E030(u8);
void fn_80131828(GameCam* c) {
    u32 v;
    int a;
    if (lbl_804CB5B8->v48() & 0x40) {
        c->mode = (c->mode + 1) & 3;
        c->a.z = c->distance(c->mode);
    }
    v = lbl_804CB5B8->v48();
    if (fn_80060728(lbl_803CAB38)->b16) {
        if (v & 0x1000000) {
            v &= ~0x1000000;
            v |= 0x2000000;
        } else if (v & 0x2000000) {
            v &= ~0x2000000;
            v |= 0x1000000;
        }
    }
    c->turn(v);
    if (c->a.x > 45.0f) c->a.x = 45.0f;
    if (c->a.x < -45.0f) c->a.x = -45.0f;
    if (-22.5f < c->a.x && c->a.x < 22.5f) c->a.x = 0.0f;
    if (fn_80060728(lbl_803CAB38)->b15) {
        c->a.y += (f32)lbl_804CB5B8->v5C() / 32.0f;
    } else {
        c->a.y -= (f32)lbl_804CB5B8->v5C() / 32.0f;
    }
    if (c->a.y < 0.0f) c->a.y *= 0.5f;
    if (c->a.y > 50.0f) c->a.y = (50.0f + c->a.y) / 2.0f;
    a = 255.0f - 1.7f * (f32)lbl_804CB5B8->v74();
    if (a > 0xff) a = 0xff;
    if (a < 0) a = 0;
    fn_8007E030(a);
}
}
