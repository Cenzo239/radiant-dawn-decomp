/* Reset the three map cameras and make the first one current (proposed name: MapCameraInit).
   Check with --symbol-map fn_8012FA44.symbols.json: the cameras are the file statics of mapcam.h at
   lbl_804133B8, constructed by fn_8013157C (vtable pointer at +0x6C). CamInit's place in the
   original file is before fn_8012F558 (see fn_8012F558.cpp). */
#include "game/rH_80112B48/mapcam.h"
extern "C" {
extern u8 lbl_804CB818;
extern u8 lbl_804CB819;
extern u8 lbl_804CB820;
extern MapCam* lbl_804CB81C;
extern MapView* fn_8000F470(void);
/* Taking the base class matters: with the upcast CW loads the 0 before it forms the camera's address,
   which gives the shared 0 the register below the first camera's (r28, r29). */
static inline void CamClearMode(MapCamBase* c) {
    c->mode = 0;
}
static inline void CamInit(MapCam* c) {
    CamClearMode(c);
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
void fn_8012FA44(void) {
    CamInit((MapCam*)&sMapCam0);
    CamInit((MapCam*)&sMapCam1);
    CamInit((MapCam*)&sMapCam2);
    lbl_804CB820 = 0;
    lbl_804CB81C = (MapCam*)&sMapCam0;
}
}
