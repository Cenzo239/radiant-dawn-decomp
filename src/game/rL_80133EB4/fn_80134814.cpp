/* Resets the map's render settings to their defaults: 80134814, called when the map model is set up (fn_80138E6C)
   and when it is freed (fn_80138000). Proposed name: MapSettings_Reset. fn_8013498C and fn_80134B80 save and load
   the same variables. */
#include "game/rL_80133EB4/types.h"
#pragma use_lmw_stmw on

struct Color { u8 r, g, b, a; };

extern "C" {
extern u8 lbl_804CB830;                /* map mode, 1 and 2 look like the fog of war modes */
extern u8 lbl_804CB834[4];             /* [0]: weather */
extern u8 lbl_804CB838;                /* flags, most of them for the map camera */
extern u8 lbl_804CB839;                /* fog type */
extern u8 lbl_804CB83A, lbl_804CB83B;  /* fog start, end */
extern Color lbl_804CB83C;             /* fog colour */
extern s16 lbl_804CB840, lbl_804CB842, lbl_804CB844; /* light direction x, y, z */
extern s8 lbl_804CB846;                /* id of the saved camera node, -1 for none */
extern s16 lbl_804CB848, lbl_804CB84A; /* its x, y, in 1/64 */
extern u8 lbl_804CB84C;                /* wrapped scrolling on */
extern s8 lbl_804CB84D, lbl_804CB84E;  /* map origin x, y */
extern s8 lbl_804CB84F, lbl_804CB850;  /* step x, y */
extern u8 lbl_804CB851, lbl_804CB852;  /* length and frame counter of the step */
extern Color lbl_80413BE8[4];          /* direct light colours */
extern Color lbl_80413BF8[4];          /* ambient light colours */

void fn_80134814(void) {
    int i;
    lbl_804CB830 = 0;
    for (i = 0; i < 4; i++) {
        lbl_804CB834[i] = 0;
    }
    lbl_804CB839 = 0;
    lbl_804CB83A = 0;
    lbl_804CB83B = 0;
    lbl_804CB840 = -90;
    lbl_804CB842 = 0;
    lbl_804CB844 = 0;
    lbl_804CB846 = -1;
    lbl_804CB848 = 0;
    lbl_804CB84A = 0;
    lbl_804CB838 = 0;
    lbl_804CB83C = (Color){0xFF, 0xFF, 0xFF, 0xFF};
    for (i = 0; i < 4; i++) {
        lbl_80413BF8[i] = (Color){0x80, 0x80, 0x80, 0xFF};
        lbl_80413BE8[i] = (Color){0xFF, 0xFF, 0xFF, 0xFF};
    }
    lbl_804CB84C = 0;
    lbl_804CB84D = 0;
    lbl_804CB84E = 0;
    lbl_804CB84F = 0;
    lbl_804CB850 = 0;
    lbl_804CB851 = 0;
    lbl_804CB852 = 0;
}
}
