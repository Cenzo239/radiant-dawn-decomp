/* The static initialiser of the camera file (fn_8013157C) and the small methods of the three camera classes (mapcam.h);
 * the two long ones are fn_80131628.cpp and fn_80131828.cpp. Check with --symbol-map fn_8013157C.symbols.json.
 *
 * fn_8013157C is the compiler's own __sinit in the original: it constructs the three static cameras. With real objects
 * the compiler emits the same code under the name `__sinit_..._cpp`, which the checker cannot credit, so the
 * constructors are called by hand on plain storage. Each stores the vtable of the base class and at once its own; the
 * first store is dead, and the vtable of the base class is not in the DOL.
 */
#include "game/rH_80112B48/mapcam.h"

extern "C" {

#if TARGET_PC /* the port takes the vtables from the dtk split */
extern u8 lbl_80385E98[]; /* EventCam */
extern u8 lbl_80385EB8[]; /* TodayCam */
extern u8 lbl_80385ED8[]; /* GameCam */

void fn_8013157C(void) {
    sMapCam0.vt = lbl_80385ED8;
    sMapCam1.vt = lbl_80385EB8;
    sMapCam2.vt = lbl_80385E98;
}
#else
/* __ct is the compiler's own name of a constructor (a placement new tests the address first) */
void fn_8013157C(void) {
    ((GameCam*)&sMapCam0)->__ct();
    ((TodayCam*)&sMapCam1)->__ct();
    ((EventCam*)&sMapCam2)->__ct();
}
#endif

/* EventCam */
f32 fn_801315B8(EventCam*, int) {
    return 16.0f;
}

void fn_801315C0(EventCam* c) {
    c->b.z = c->a.z;
    c->b.x = c->a.x;
    c->b.y = c->a.y;
}

void fn_801315DC(EventCam*) {
}

const char* fn_801315E0(EventCam* c) {
    return c->title();
}

/* TodayCam */
f32 fn_801315EC(TodayCam* c, int zoom) {
    return c->zoomDistance(zoom);
}

const char* fn_801317E0(TodayCam* c) {
    return c->title();
}

/* GameCam */
f32 fn_801317EC(GameCam* c, int zoom) {
    return c->zoomDistance(zoom);
}

const char* fn_80131AE0(GameCam* c) {
    return c->title();
}

}
