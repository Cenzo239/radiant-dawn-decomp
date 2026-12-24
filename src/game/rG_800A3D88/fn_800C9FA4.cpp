/* Font setup: makes the five fonts besides the system font and loads the two icon sheets. */
#include "game/rG_800A3D88/textfont.h"

extern "C" {

void* fn_80079150(int size); /* operator new */
Font* fn_80077348(void*);    /* constructor of a font */
void fn_80077478(Font* f, const char* name, int flags, int);

void fn_800C9FA4() {
    Font** h = &lbl_803E7260[1];
    const char** s = lbl_80382A20[1];
    int i;
    for (i = 1; i < 6; i++, s += 2) {
        void* m = fn_80079150(0x10);
        if (m != NULL) m = fn_80077348(m);
        *h = (Font*)m;
        fn_80077478(*h, s[fn_801D09F0()], 0x880, 0);
        h++;
    }
    lbl_804CB6E0.load();
    lbl_804CB6E8.load();
    lbl_804CB6F0 = &lbl_804CB6E0;
}

}
