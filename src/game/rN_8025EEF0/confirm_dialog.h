#ifndef RN_8025EEF0_CONFIRM_DIALOG_H
#define RN_8025EEF0_CONFIRM_DIALOG_H
/* Confirm dialog (E_SysMessWin, 0x802828B4-0x80283B08): the type and the cursor helpers its files share.
   The helpers are plain static functions: the compiler inlines their calls, but also compiles them on their own, and
   that is where the first constants of the dialog's .sdata2 are made: the int conversion constant at 0x804D08E8 by
   slideCursor, then 0.0f, 100.0f, 1.0f, -20.0f and 20.0f by drawCursor. */
#include "game/rN_8025EEF0/prim2d.h"

struct Dlg {
    s16 fl;                      /* 1: cursor shown */
    s16 cx, cy, m6, m8, mA, mC;  /* cursor position, slide from, slide to */
    s16 cnt, max;                /* slide frames left, total */
    s16 st;                      /* 1: visible, 2: YES/NO labels, 4: icon */
    s16 state, sel, dx, dy, w, h;
    s16 m20, m22, m24, m26;      /* YES position, NO position */
    s16 fr;                      /* frame of the opening or closing */
    char line[2][7][0x41];       /* lines of the two texts */
    s8 nline[2];
};

extern "C" {
f32 fn_8017F68C(int mode, f32 from, f32 to, f32 t, f32 dur); /* interpolate */
void fn_801BCA5C(f32 v);
void fn_800712E8(int x, int y, int a);
}

/* One frame of the cursor's slide */
static void slideCursor(Dlg* d) {
    if ((d->fl & 1) && d->cnt > 0) {
        d->cnt--;
        d->cx = fn_8017F68C(4, d->m6, d->mA, d->max - d->cnt, d->max);
        d->cy = fn_8017F68C(4, d->m8, d->mC, d->max - d->cnt, d->max);
    }
}

static void drawCursor(Dlg* d) {
    if (d->fl & 1) {
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, 100.0f, 1.0f);
        fn_8007E164();
        fn_801BCA5C(-20.0f);
        fn_800712E8(d->cx, d->cy, 1);
        fn_801BCA5C(20.0f);
    }
}

#endif
