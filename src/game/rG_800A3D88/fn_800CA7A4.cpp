// Text height: tallest scaled line in a string with #-escapes.
#include "game/rG_800A3D88/textfont.h"

extern "C" {

f64 fn_80295AA4(f64, f64); /* pow */
int fn_800CA1B4(char**, u32);
int fn_80077BF0();

int fn_800CA7A4(char* s, int idx, f32 f) {
    if (idx == -1) idx = 0;
    int prev = UseFont(idx);
    int best = 0;
    f32 m = 1.0f;
    TextIcons* save = lbl_804CB6F0;
    while (*s) {
        if (*s++ == '#') {
            switch (*s++) {
            case 'A': case 'B': case 'C': case 'G': case 'I': case 'R': case 'X': case 'x':
                s += 2;
                break;
            case 'P':
                s += 3;
                break;
            case 'K':
                save = lbl_804CB6F0;
                UseIcons(&lbl_804CB6E8);
                break;
            case 'k':
                UseIcons(save);
                break;
            case 'F':
                {
                    int n = fn_800CA1B4(&s, 2);
                    if (n == -1) n = 0;
                    UseFont(n);
                }
                break;
            case 'S': case 'Y':
                {
                    f32 v = (u32)fn_800CA1B4(&s, 2); v = v / 64.0f;
                    if (v > m) m = v;
                }
                break;
            case '#': case 'y':
                break;
            }
        } else {
            f32 v = f * (m * (f32)fn_80077BF0());
            f32 d = fn_80295AA4(10.0, 0.0);
            int h = (int)((f32)(int)(d * (v + 0.5f / d)) / d);
            if (best < h) best = h;
        }
    }
    if (prev == -1) prev = 0;
    UseFont(prev);
    return best;
}
}
