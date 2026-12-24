/* fn_801BD420 (0x360): exact. Draws a signed number with the digit tiles (tile 0x22, 13x20 cells: column 0 is the sign,
   then the digits), blinking when `blink` is set. Proposed name: drawSignedNumber.
   Levers: `fl` as a conditional expression, together with `int v0` for the sign (the digits keep `s16 v0`); with
   `fl = 0x11; if (blink) fl = 0x51;` the branches are the same but 28 words of the sign's call differ.
   fn_801BC88C is declared with the floats before its last two integers, which keeps the two zeros of the sign's call
   apart; the argument registers are the same as with the order in drawinl.h. */
#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/uinfo_str.h"
#pragma pool_strings on
#pragma readonly_strings on

extern "C" {
typedef struct GXColor2 { u8 r, g, b, a; } GXColor2;
extern void* lbl_804CB588;
extern int fn_8028DB44(int);                       /* abs */
extern double fn_80295940(double);                 /* sin */
extern u32 strlen(const char*);
extern int fn_80290DDC(char*, const char*, ...);   /* sprintf */
extern int fn_8017F990(int, int);
extern void fn_801BC88C(void* arch, int tile, GXColor2 c, f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 v0, f32 u1, f32 v1, int flags, u32 pal);

/* the sign and the digits: the same code, but the original has a colour template for each (.sdata2 0x804CF4B0,
   0x804CF4B4) */
static inline void Sign(void* arch, u8 a, int fl, s16 x, s16 y, s16 u, s16 v) {
    GXColor2 c = {a, a, a, 0xFF};
    fn_801BC88C(arch, 0x22, c, x, y, x + 13, y + 20, u, v, u + 13, v + 20, fl, 0);
}
static inline void Digit(void* arch, u8 a, int fl, s16 x, s16 y, s16 u, s16 v) {
    GXColor2 c = {a, a, a, 0xFF};
    fn_801BC88C(arch, 0x22, c, x, y, x + 13, y + 20, u, v, u + 13, v + 20, fl, 0);
}

void fn_801BD420(int v, int blink, f32 x, f32 y) {
    char buf[8];
    if (v != 0) {
        int fl;
        int a;
        s16 px;
        void* arch;
        char* s;
        int i;
        int n;
        f32 f;
        int len;
        s16 py;
        n = fn_8028DB44(v);
        arch = lbl_804CB588;
        {
            f32 ph = fn_8017F990(0, 3000) / 3000.0f; /* its own local: 3000.0f comes before 2 pi in .sdata2 */
            f = 1.0f + (f32)fn_80295940(6.2831855f * ph);
        }
        if (blink) a = 24.0f * f; else a = 0xFF;
        fl = blink ? 0x51 : 0x11;
        {
            int v0 = v > 0 ? 0 : 20;
            s16 ix = x;
            s16 iy = y;
            s16 u0 = 0;
            Sign(arch, a, fl, ix, iy, u0, v0);
        }
        fn_80290DDC(buf, "%d", n);
        len = strlen(buf);
        {
            s16 v0 = v > 0 ? 0 : 20;
            px = 13.0f + x;
            py = 2.0f + y;
            s = buf;
            for (i = 0; i < len; i++, s++) {
                s16 u0 = (*s - 0x2F) * 13;
                Digit(arch, a, fl, px, py, u0, v0);
                px += 11;
            }
        }
    }
}
}
