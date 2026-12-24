/* TodayCam::control: zoom step from a button, pitch and turn from the stick. */
#include "game/rH_80112B48/campad.h"
#include "game/rH_80112B48/mapcam.h"
extern "C" {
void fn_80131628(TodayCam* c) {
    if (lbl_804CB5B8->v48() & 0x40) {
        c->mode = (c->mode + 1) & 3;
        c->a.z = c->distance(c->mode);
    }
    c->a.y -= (f32)lbl_804CB5B8->v5C() / 48.0f;
    if (c->a.y < 0.0f) c->a.y *= 0.5f;
    if (c->a.y > 50.0f) c->a.y = (50.0f + c->a.y) / 2.0f;
    c->a.x -= (f32)lbl_804CB5B8->v58() / 48.0f;
    if (c->a.x < -45.0f) c->a.x = (c->a.x - 45.0f) / 2.0f;
    if (c->a.x > 45.0f) c->a.x = (45.0f + c->a.x) / 2.0f;
    if (lbl_804CB5B8->v58() == 0) {
        f32 x = c->a.x;
        if (x >= -5.0f && x <= 5.0f) c->a.x *= 0.9f;
    }
}
}
