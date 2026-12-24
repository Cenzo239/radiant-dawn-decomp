/* fn_801D65EC: draw a gradient-coloured textured quad (render flags fl | 2) at (x, y) with the size
 * of src and corner colours g[0..3]. Flip bit 0 mirrors horizontally (swapping the top colour pair),
 * bit 1 vertically (swapping the bottom pair), bits 8/9 call fn_80080690/fn_800806E0.
 * With copy propagation on, the addresses of fn_80080940's four colour copies are set up first to
 * last; the original sets them up last to first, as this function does with it off. The swap reads
 * its second colour through a pointer taken after the first one is saved, which forms the operands
 * of the first self-assignment check in the original order. */
#include "game/rR_80175E5C/types.h"

#pragma push
#pragma opt_propagation off
static inline void SwapColor(Color& a, Color& b) {
    u32 t = *(u32*)&a; /* the original copies a word here and bytes everywhere else */
    const Color* p = &b;
    a = *p;
    b = *(Color*)&t;
}

extern "C" void fn_801D65EC(int x, int y, int fl, Rect* src, const Color* g, int flip) {
    fn_8007E154();
    fn_8007E174(0, fl | 2);
    fn_8007E164();
    Color c0 = g[0];
    Color c1 = g[1];
    Color c2 = g[2];
    Color c3 = g[3];
    fn_800800D4(3);
    fn_80080388(x, y, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    if (flip & 1) {
        fn_80080494();
        SwapColor(c0, c1);
    }
    if (flip & 2) {
        fn_800804B4();
        SwapColor(c2, c3);
    }
    fn_80080578(0);
    if (flip & 0x100) fn_80080690();
    if (flip & 0x200) fn_800806E0();
    fn_80080940(c0, c1, c2, c3);
    fn_80080308();
}
#pragma pop
