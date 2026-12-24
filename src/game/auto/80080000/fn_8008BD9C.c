/* video.cpp: wait until the alarm that fn_8008BDDC sets for progressive scan has gone off. */
#include "game/rJ_800799AC/video.h"

void fn_80330018(void); /* VIWaitForRetrace */

void fn_8008BD9C(void) {
    while (lbl_804CB5F4 & 0x1000000) {
        fn_80330018();
    }
}
