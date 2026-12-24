/* fn_80282FF4: draw the confirm dialog. Exact.
 * Levers: integer-first fn_8017F68C and float-first, s16-position fn_800CB3A8 prototypes; off as -(bit) & 0x28 (the
 * ternary with two constants is coloured before every other local); off reused as the running offset of the last text
 * block; ax returned by reference like w, h and ay; declaration order; ty as a named local in the last loop. */
/* Confirm dialog: draw */
#pragma inline_max_size(4000)
#include "game/rN_8025EEF0/confirm_dialog.h"

extern "C" {

extern char lbl_80373AA0[];
extern void* lbl_804CB58C;
int fn_800CA3DC(const char* s, int a, f32 v);
void fn_801BCA94(void);
void fn_8006FE30(f32 a, f32 b, f32 c, f32 d, int e);
u16** fn_80006A0C(void* tex, int i);
void fn_80080348(f32 a, f32 b, f32 c, f32 d);
void fn_80080368(f32 a, f32 b, f32 c, f32 d);
void fn_800CB3A8(f32 s, f32 t, s16 x, s16 y, int a, int b, int c, const char* f, ...);

enum WinKind { WK_3B = 0x3B, WK_3C = 0x3C };

#define YF(v) ((v - p->dy) + y + off + 4)
#define XF(v) (x + v - p->dx)
static inline void icon(Dlg* p, s16 x, s16 y, u32& w, u32& h, s16& ax, s16& ay) {
    void* m;

        m = lbl_804CB58C;
        u16* d = *fn_80006A0C(m, 0x25);
        w = d[1];
        h = d[0];
        ax = (x + p->w / 2 - 0x18);
        ay = y + 0x10;
        fn_8007E154();
        fn_8007E374(m, 0x25, 0x11);
        fn_8007E164();
        fn_800800D4(1);
        fn_80080348(ax, ay, 0.0f, 0.0f);
        fn_80080368((int)(ax + w), (int)(ay + h), w, h);
        fn_80080308();
    }

void fn_80282FF4(Dlg* p) {
    s16 x;
    u32 w;
    int i;
    char* s2;
    int off;
    s16 ay;
    char* s;
    int yy;
    s16 ax;
    int icn;
    int i2;
    s16 y;
    u32 h;

    if (!(p->st & 1)) return;
    {
        f32 sc = fn_8017F68C(0, 0.0f, 1.0f, p->fr, 5.0f);
        fn_8007E154();
        fn_8007E4E4(304.0f, 244.0f, 120.0f, sc);
        fn_8007E164();
    }
    {
        x = 0.5f * (f32)-p->w;
        y = 0.5f * (f32)-p->h;
        fn_801BCA5C(-10.0f);
    }
    {
        fn_8006FE30(x, y, p->w, p->h, (p->st & 4) ? WK_3C : WK_3B);
    }
    fn_801BCA5C(-3.0f);
    icn = p->st & 4;
    icn = (int)(u32)icn; /* no-op cast: swaps the r3/r4 temps of this block, no other meaning */
    off = -((p->st >> 2) & 1) & 0x28;
    if ((u16)((u16)icn != 0) == 1) icon(p, x, y, w, h, ax, ay);
    fn_801BCA94();
    s = p->line[0][0];
    yy = y + off + 0xE;
    for (i = 0; i < p->nline[0]; i++) {
        int t = fn_800CA3DC(s, -1, 1.0f);
        fn_800CB3A8(1.0f, 0.0f, (s16)-(0.5f * (f32)t - (f32)(x + p->w / 2)), yy, 1, 1, 0, s);
        s += 0x41;
        yy += 0x14;
    }
    switch (p->sel) {
    case 1:
        fn_800CB3A8(1.0f, 0.0f, XF(p->m20), YF(p->m22), 1, 1, 0, fn_800D0864(lbl_80373AA0));
        fn_800CB3A8(1.0f, 0.0f, XF(p->m24), YF(p->m26), 1, 1, 0, fn_800D0864(lbl_80373AA0 + 7));
        break;
    }
    s2 = p->line[1][0];
    off *= 2;
    for (i2 = 0; i2 < p->nline[1]; i2++) {
        int t = fn_800CA3DC(s2, -1, 1.0f);
        int ty = off + 0x20 - p->dy + y;
        fn_800CB3A8(1.0f, 0.0f, (s16)-(0.5f * (f32)t - (f32)(x + p->w / 2)), ty + p->m22, 1, 1, 0, s2);
        s2 += 0x41;
        off += 0x14;
    }
    fn_801BCA5C(13.0f);
    drawCursor(p);
}

}
