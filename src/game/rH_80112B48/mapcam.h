#ifndef RH_MAPCAM_H
#define RH_MAPCAM_H
/* The map camera of 0x8012F070..0x80131AE4 (names guessed): the view it drives, its class and the
   three camera objects. The objects are file statics of one original TU, so the files that use them
   share this one definition. */
#include "game/rH_80112B48/types.h"

struct MapView {
    u16 flags;
    u8 pad[0xd2];
    Vec d4; Vec e0; Vec ec; Vec f8;
    f32 v104; f32 v108; f32 v10c;
};

struct MapCamBase {
    MapView* view;   /* 0x00 */
    Vec a;           /* 0x04: angles and distance to reach */
    Vec b;           /* 0x10: angles and distance now */
    int mode;        /* 0x1C */
    Vec mn;          /* 0x20 */
    Vec mx;          /* 0x2C */
    Vec cur;         /* 0x38 */
    Vec tgt;         /* 0x44 */
    Vec v50;         /* 0x50 */
    Vec col;         /* 0x5C */
    f32 v68;         /* 0x68 */
};

class MapCam : public MapCamBase {   /* vtable pointer at 0x6C */
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual f32 v4(int);
    virtual void v5();
};

/* The camera objects as plain storage: fn_8013157C, the compiler's __sinit in the original, is a
   function of ours and stores the vtable pointers itself. */
struct MapCamObj {
    u8 b[0x6c];
    void* vt;        /* 0x6C */
};
struct MapCamObj2 {
    u8 b[0x6c];
    void* vt;        /* 0x6C */
    u8 b70[4];       /* 0x70 */
};
static MapCamObj sMapCam0;    /* lbl_804133B8: the player's camera */
static MapCamObj2 sMapCam1;   /* +0x70 */
static MapCamObj2 sMapCam2;   /* +0xE4 = lbl_8041349C: the camera of the scripts */

#endif
