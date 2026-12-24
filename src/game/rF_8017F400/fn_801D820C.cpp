/* Exact: fn_801D820C. Draw a selectable icon frame: background sprite 0xA at (x, y),
 * then sprite idx of the icon sheet (fn_80006B84) tinted white when `on` (grey 80 80 80 E4 when off).
 * With `on` and `pulse` the tint pulses once a second. Drawn squeezed (0.7638191 * width) at
 * (x+6, y+6) when fn_801D09F0() returns non-zero, else at (x+4, y+4).
 * The squeezed branch takes the width and the height as locals (`s16 w = 0.7638191f * RW(*r);
 * s16 h = RH(*r);`) before the call. Each of the two final draws is its own inline: the colour
 * temporaries of inlines get descending stack slots in expansion order (pulse 0x10, squeezed 0xC,
 * plain 8); written straight in the function body they are placed above the pulse colour. */
/* Window parts built from the sheet sprite primitives. The primitives are declared here
   with s16 and u16 arguments, which is what the callers extend to; the definitions in
   fn_801D60D0.cpp take int. */
#include "game/rR_80175E5C/u_801D5DC4.h"

extern "C" {
void fn_801D60D0(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, int flip);
void fn_801D6A4C(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);
void fn_801D6D68(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);
int fn_801D09F0();
long long OSGetTime();
long long fn_8028C418(long long, long long); /* __div2i */
long long fn_8028C634(long long, long long); /* __mod2i */
f32 fn_8028C764(long long); /* __cvt_sll_flt */
f64 fn_80295940(f64);
void fn_80006B84(void*, void*, void*, int, int);
#define ALPHAQ(v) do { fn_8007E154(); fn_8007E720(v); fn_8007E164(); } while (0)

struct GC { u8 r, g, b, a; };
/* the pulse colour's template (00 00 00 FF, lbl_804CF7FC) comes first in the pool, before the
   two base colours: the original builds it in an inline defined before baseCol */
static inline void pulseCol(GC& c, u16 v) {
    GC t = {v, v, v, 0xFF};
    c = t;
}
static inline GC baseCol(int on) {
    if (on) {
        GC t = {0xFF, 0xFF, 0xFF, 0xFF};
        return t;
    }
    GC t = {0x80, 0x80, 0x80, 0xE4};
    return t;
}
static inline void drawIconSqueezed(s16 x, s16 y, u16 fl, Rect* r, const GC& c) {
    s16 w = 0.7638191f * RW(*r);
    s16 h = RH(*r);
    fn_801D6D68(x + 6, y + 6, w, h, fl, r, Color(c.r, c.g, c.b, c.a), 0);
}
static inline void drawIcon(s16 x, s16 y, u16 fl, Rect* r, const GC& c) {
    fn_801D6A4C(x + 4, y + 4, RW(*r), RH(*r), fl, r, Color(c.r, c.g, c.b, c.a), 0);
}
void fn_801D820C(s16 x, s16 y, int idx, int on, int pulse, u16 fl) {
    ALPHAQ(on ? -1.0f : -0.0f);
    SPR(0xA);
    fn_801D60D0(x, y, RW(lbl_804CBAE0), RH(lbl_804CBAE0), fl, &lbl_804CBAE0, 0);
    ALPHAQ(on ? 1.0f : 0.0f);
    Rect* r = &lbl_804CBAE8;
    ALPHAQ(on ? -1.01f : -0.01f);
    GC c = baseCol(on);
    if (on && pulse) {
        /* the time within the second (the local keeps the pool order: 1000.0f, then the 2 pi) */
        f32 t = fn_8028C764(fn_8028C634(fn_8028C418(OSGetTime(), (*(u32*)0x800000F8 / 4) / 1000), 1000)) / 1000.0f;
        f32 s = fn_80295940(6.2831855f * t);
        u16 v = 255.0f * (0.5f * (1.0f + s) + 0.5f);
        if (v > 0xFF) v = 0xFF;
        pulseCol(c, v);
    }
    fn_80006B84(lbl_804CBDF8, &lbl_8041EF60, &lbl_8041EF80, 0, idx);
    if (fn_801D09F0()) {
        drawIconSqueezed(x, y, fl, r, c);
    } else {
        drawIcon(x, y, fl, r, c);
    }
    ALPHAQ(on ? 1.01f : 0.01f);
}
}
