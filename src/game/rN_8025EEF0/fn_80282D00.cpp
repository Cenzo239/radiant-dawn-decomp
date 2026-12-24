/* Confirm dialog: per-frame update */
#pragma inline_max_size(4000)
#include "game/rN_8025EEF0/confirm_dialog.h"

extern "C" {

extern char lbl_80373AA0[];
int fn_800CA3DC(const char* s, int a, f32 v);

void fn_80282D00(Dlg* p) {
/*P*/
    s16 a;
    s16 b;
    int d;
    u16 x;
    int yi;
    s16 y;
    s16 c;
    int k;
    int xi;
    s16 q;
/*E*/
    switch (p->state) {
    case 0:
        p->st = 0;
        break;
    case 100:
        p->st |= 1;
        p->state = 0x6E;
    case 0x6E:
        if (++p->fr >= 5) {
            p->fr = 5;
            p->state = 200;
        }
        break;
    case 200:
        break;
    case 300:
        p->st |= 1;
        p->state = 0x136;
    case 0x136:
        if (--p->fr <= 0) {
            p->fr = 0;
            p->state = 0;
            p->st = 0;
        }
        break;
    }
    a = fn_800CA3DC(fn_800D0864(lbl_80373AA0), -1, 1.0f);
    b = fn_800CA3DC(fn_800D0864(lbl_80373AA0 + 7), -1, 1.0f);
    k = (p->st & 4) ? 0x28 : 0;
    switch (p->sel) {
    case 0:
    case 1:
xi = (0x260 - p->w) / 2;
p->dx = xi;
yi = (0x1E0 - p->h) / 2;
p->dy = yi;
q = (p->w - a - b) / 3;
p->m20 = xi + q;
c = yi + k + 0x12 + p->nline[0] * 0x14;
p->m24 = xi + a + q * 2;
p->m22 = c;
p->m26 = c;
            break;
    }
    slideCursor(p);
}

}
