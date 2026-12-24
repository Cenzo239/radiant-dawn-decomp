/* fn_801D7D38: exact (round m13: block locals of both branches moved to the top as separate variables
   by/bx and by2/bx2, declaration order by search). Address is in rF's range; helpers from rR_80175E5C/fn_801D772C.cpp, body from rR_80175E5C/wip/fn_801D772C.cpp */
/* Window parts built from the sheet sprite primitives. The primitives are declared here
   with s16 and u16 arguments, which is what the callers extend to; the definitions in
   fn_801D60D0.cpp take int. */
#include "game/rR_80175E5C/u_801D5DC4.h"

extern "C" {
void fn_801D60D0(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, int flip);
void fn_801D620C(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, int flip);
void fn_801D68E4(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);
void fn_801D6BC0(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);

static inline void Alpha(f32 v) { fn_8007E154(); fn_8007E720(v); fn_8007E164(); }

/* The scroll bar: the bar with its two ends, then the handle (bh high, at top) in the colour col. */
void fn_801D7D38(s16 x, s16 y, int unused, s16 w, s16 top, int bh, const Color& col, u16 fl) {
    f32 s;
    int by;
    int bx;
    void* st;
    Rect* r;
    int hh;
    int by2;
    int bx2;
    st = fn_8007E4C4(&s);
    SPRB(2);
    Alpha(-0.2f);
    fn_801D60D0(x, y - RH(lbl_804CBDE8), RW(lbl_804CBDE8), RH(lbl_804CBDE8), fl, &lbl_804CBDE8, 0);
    fn_801D60D0(x, y + w, RW(lbl_804CBDE8), RH(lbl_804CBDE8), fl, &lbl_804CBDE8, 2);
    Alpha(0.2f);
    SPRB(3);
    fn_801D620C(x - 4, y, RW(lbl_804CBDF0), w, fl, &lbl_804CBDF0, 0);
    Alpha(-0.1f);
    r = &lbl_804CBDD8;
    if (bh >= RH(lbl_804CBDD8) * 2) {
        SPRB(0);
        by = y + top;
        bx = x + 2;
        fn_801D68E4(bx, by, RW(*r), RH(*r), fl, r, Color(col), 0);
        fn_801D68E4(bx, bh + by - RH(*r), RW(*r), RH(*r), fl, r, Color(col), 2);
        SPRB(1);
        fn_801D6BC0(bx, by + RH(lbl_804CBDD8), RW(lbl_804CBDE0), bh - RH(lbl_804CBDD8) * 2, fl, &lbl_804CBDE0, Color(col), 0);
    } else {
        SPRB(0);
        hh = bh >> 1;
        by2 = y + top;
        bx2 = x + 2;
        fn_801D6BC0(bx2, by2, RW(*r), hh, fl, r, Color(col), 0);
        fn_801D6BC0(bx2, hh + by2, RW(*r), hh, fl, r, Color(col), 2);
    }
    Alpha(0.1f);
    fn_8007E478(st, s);
}
}
