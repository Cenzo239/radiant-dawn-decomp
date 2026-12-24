/* Set the camera zoom mode, 8012F5CC. */
#include "game/rH_80112B48/mapcam.h"
#pragma auto_inline off
extern "C" {
void fn_8012F5CC(MapCam* c, int m) {
    c->mode = m = m & 3;
    c->a.z = c->distance(c->mode);
}
}
