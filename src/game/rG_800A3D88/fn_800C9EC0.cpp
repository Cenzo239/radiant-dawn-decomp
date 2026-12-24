/* The fonts of the texts: the variables of the original file 0x800C9770-0x800CD204 (textfont.h), the load of the system
 * font and the preload of the others and of the icons. */
#include "game/rG_800A3D88/textfont.h"

#pragma readonly_strings on /* the file names are in .rodata */

extern "C" {

int fn_80077C4C(int);
Font* fn_80077DD4(); /* the font of the glyph functions */

#if !TARGET_PC /* the port takes the data objects from the dtk split */
const char* lbl_80382A20[6][2] = {
    {"Fonts/system.cms", "Fonts/system_w.cms"},
    {"Fonts/fe_font.cms", "Fonts/fe_font_w.cms"},
    {"Fonts/talk.cms", "Fonts/talk_w.cms"},
    {"Fonts/bigkana.cms", "Fonts/bigkana_w.cms"},
    {"Fonts/alpha.cms", "Fonts/alpha_w.cms"},
    {"Fonts/ruby.cms", "Fonts/ruby.cms"},
};

/* The two icon sheets as plain memory: an object of a class with a constructor would get a static initialiser of its own
   next to fn_800CCEEC. */
namespace memory {
struct IconSheet { const void* vt; void* file; };
IconSheet lbl_804CB6E0;
IconSheet lbl_804CB6E8;
}
TextIcons* lbl_804CB6F0;
int lbl_804CB6F4;
Font* lbl_803E7260[6];
#endif

void fn_800C9EC0() {
    if (lbl_804CB6F4 == 0) {
        fn_80077C4C(0);
        fn_80077DB0(0);
        lbl_803E7260[0] = fn_80077DD4();
        lbl_804CB6F4 = 1;
    }
}

void fn_800C9F0C() {
    const char** s = lbl_80382A20[1];
    int i;
    for (i = 1; i < 6; i++, s += 2) {
        fn_8023F1A0(s[fn_801D09F0()], 0xC80);
    }
    lbl_804CB6E0.preload();
    lbl_804CB6E8.preload();
}

}
