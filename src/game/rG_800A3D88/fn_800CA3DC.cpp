// Text width: walks a string with #-escapes (colour, scale, font, icons) and sums the advances.
#include "game/rG_800A3D88/textfont.h"

extern "C" {

f64 fn_80295AA4(f64, f64); /* pow */
int fn_800CA1B4(char**, u32);
char* fn_800776F8(char*, int*);

int fn_800CA3DC(char* s, int idx, f32 f) {
    if (idx == -1) idx = 0;
    int prev = UseFont(idx);
    f32 w = 0.0f;
    f32 m = 1.0f;
    TextIcons* save = lbl_804CB6F0;
    while (*s) {
        int icon = 0;
        f32 adv;
        if (*s == '#') {
            char* p = s;
            s = p + 2;
            switch (p[1]) {
            case 'A': case 'B': case 'C': case 'G': case 'I': case 'R': case 'Y': case 'y':
                s += 2;
                continue;
            case 'S': case 'X':
                m = (u32)fn_800CA1B4(&s, 2) / 64.0f;
                continue;
            case 'D': case 's': case 'x':
                m = 1.0f;
                continue;
            case '#':
                s--;
                break;
            case 'P':
                s += 3;
                icon = 1;
                break;
            case 'K':
                save = lbl_804CB6F0;
                UseIcons(&lbl_804CB6E8);
                continue;
            case 'k':
                UseIcons(save);
                continue;
            case 'F':
                {
                    int n = fn_800CA1B4(&s, 2);
                    if (n == -1) n = 0;
                    UseFont(n);
                }
                continue;
            case 'E': case 'O': case 'c': case 'e': case 'i': case 'o':
                continue;
            }
        }
        if (icon == 0) {
            int a;
            s = fn_800776F8(s, &a);
            adv = f * ((f32)a * m);
        } else {
            adv = (f32)lbl_804CB6F0->drawW();
        }
        w += adv;
    }
    if (prev == -1) prev = 0;
    UseFont(prev);
    f32 d = fn_80295AA4(10.0, 0.0);
    return (int)((f32)(int)(d * (w + 0.5f / d)) / d);
}
}
