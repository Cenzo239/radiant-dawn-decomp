/* Dictionary relation chart: help bar
 *
 * Shape note: fn_802662EC matches only when an earlier function of the file reads a parameter in some instruction.
 * First in its file, the same code loads the 0.0f and 255.0f of the second fn_8017F68C call in the opposite order
 * (4 words). In the original unit (0x8025F6B8..) many such functions come before it. fn_80263B4C is one of them,
 * an exact callback whose home is fn_8025F6A0.cpp, and stands in for the rest here. */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

/* Rect from a stored s16 box */
struct Box { s16 x, y, w, h; };

extern "C" {

f32 fn_8017F68C(int mode, f32 from, f32 to, f32 t, f32 dur); /* interpolate */
void fn_801BCA5C(f32 v);
const char* fn_800CEB4C(void);
const char* fn_800CEC24(void);
const char* fn_800CEDD4(void);
const char* fn_800CEEAC(void);
const char* fn_800CF2D8(void);
void fn_80291110(char* a, const char* b);
void fn_801C6D9C(const char* s, int textAlpha, int barAlpha, int left);

void fn_80263B4C(void*, Box* b) { fn_803080DC(b->x, b->y, b->w, b->h); }

void fn_802662EC(void) {
    char buf[0x60];
    char sub[0x20];
    u8 text;
    u8 bar;
    u8 cut;
    u8 alpha;

    text = fn_8017F68C(0, 0.0f, 255.0f, lbl_804CC008->m52, 24.0f);
    bar = fn_8017F68C(0, 0.0f, 255.0f, lbl_804CC008->m50, 24.0f);
    if (lbl_804CC008->m4C == 1) {
        lbl_804CC008->m50 += 2;
        if (lbl_804CC008->m50 > 0x18) {
            lbl_804CC008->m50 = 0x18;
        }
        lbl_804CC008->m52 += 1;
        if (lbl_804CC008->m52 > 0x18) {
            lbl_804CC008->m52 = 0x18;
        }
    } else {
        lbl_804CC008->m50 -= 2;
        if (lbl_804CC008->m50 < 0) {
            lbl_804CC008->m50 = 0;
        }
    }
    cut = text < 0x5A ? 0 : text;
    alpha = cut * bar / 255;
    fn_801BCA5C(-7.0f);
    fn_80290DDC(buf, lbl_80372C90 + 0x22E, fn_800CF2D8(), fn_800D0864(lbl_80372C90 + 0x191), fn_800CEEAC(),
        fn_800D0864(lbl_80372C90 + 0x242), fn_800CEDD4(), fn_800D0864(lbl_80372C90 + 0x24C), fn_800CEC24(),
        fn_800D0864(lbl_80372C90 + 0x199));
    if (lbl_804CC008->m4E == 1) {
        fn_80290DDC(sub, lbl_80372C90 + 0x1C2, fn_800CEB4C(), fn_800D0864(lbl_80372C90 + 0x257));
        fn_80291110(buf, sub);
    }
    fn_801C6D9C(buf, alpha, bar, 0);
    fn_801BCA5C(7.0f);
}

}
