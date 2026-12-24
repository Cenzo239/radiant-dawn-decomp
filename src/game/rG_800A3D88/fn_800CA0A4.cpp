/* Font reload, after a change of the screen format: reads all six fonts and the two icon sheets again. */
#include "game/rG_800A3D88/textfont.h"

extern "C" {

void fn_80077400(Font* f); /* frees the font's file */
void fn_80077478(Font* f, const char* name, int flags, int);

void fn_800CA0A4() {
    Font** h = lbl_803E7260;
    const char** s = lbl_80382A20[0];
    int i;
    for (i = 0; i < 6; i++, s += 2) {
        fn_80077400(*h);
        fn_80077478(*h, s[fn_801D09F0()], 0x80, 0);
        h++;
    }
    lbl_804CB6E0.free();
    lbl_804CB6E0.load();
    lbl_804CB6E8.free();
    lbl_804CB6E8.load();
}

}
