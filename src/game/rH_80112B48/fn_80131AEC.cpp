/* Map cursor set-up and end, and its "placed" flag (class MapCursor, mapcursor.h). */
#include "game/rH_80112B48/mapcursor.h"
extern "C" {
void fn_80131AEC(void) {
    lbl_80413510.load();
}

void fn_80131D38(void) {
    lbl_80413510.unload();
}

u8 fn_80131DC4(void) {
    return lbl_80413510.b6D4;
}

void fn_80131DD4(u8 on) {
    lbl_80413510.b6D4 = on;
}
}
