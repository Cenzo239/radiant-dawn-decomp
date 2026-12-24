#ifndef RN_8025EEF0_CONFIRM_DIALOG_H
#define RN_8025EEF0_CONFIRM_DIALOG_H
/* Confirm dialog (E_SysMessWin, 0x802828B4-0x80283B08): the type, the strings, the variables and the cursor helpers its
   files share. Only files of the link unit 0x802828B4..0x80283B08 may include it, because it defines the variables.
   The helpers are plain static functions: the compiler inlines their calls, but also compiles them on their own, and
   that is where the first constants of the dialog's .sdata2 are made: the int conversion constant at 0x804D08E8 by
   slideCursor, then 0.0f, 100.0f, 1.0f, -20.0f and 20.0f by drawCursor.
   The process script lbl_80392C18 is in fn_802828B4.cpp. */
#include "game/rN_8025EEF0/prim2d.h"

/* The strings of the functions are one pool, lbl_80373AA0, in the order in which the file first uses them. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): it gives each string its original offset in every file that
   includes this header. */
extern "C" void ConfirmDialogStrPool(const char** p) {
    p[0] = "FM_YES";                      /* 0x00 */
    p[1] = "FM_NO";                       /* 0x07 */
    p[2] = "SFX_SYS_SAVE_ERROR1";         /* 0x0D */
    p[3] = "SFX_SYS_SELECT1";             /* 0x21 */
    p[4] = "SFX_SYS_CURSOR_WINDOW_MOVE2"; /* 0x31 */
    p[5] = "SFX_SYS_CANCEL1";             /* 0x4D */
}
#endif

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

/* The variables of the original file, in the order of their addresses. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Dlg lbl_80430920;
extern char* lbl_804CC0B0[2];
extern const char* lbl_804CC0B8;
extern const char* lbl_804CC0BC;
extern const char* lbl_804CC0C0;
extern int lbl_804CC0C4;
extern u8 lbl_804CC0C8;
extern s16 lbl_804CC0CA;
extern s16 lbl_804CC0CC;
#else
Dlg lbl_80430920;         /* the dialog */
char* lbl_804CC0B0[2];    /* message ids of the two texts; fn_802828B4 replaces them by the texts */
const char* lbl_804CC0B8; /* sound of YES */
const char* lbl_804CC0BC; /* sound of NO */
const char* lbl_804CC0C0; /* sound of the B button */
int lbl_804CC0C4;         /* choice under the cursor: 0 YES, 1 NO */
u8 lbl_804CC0C8;          /* nonzero: with the icon and the error sound */
s16 lbl_804CC0CA;         /* kind: 0 message, 1 message that only its caller closes, 2 YES/NO, 3 YES/NO without B */
s16 lbl_804CC0CC;         /* answer: 0 none yet, 1 YES, 2 NO, 3 message closed, 4 B */
#endif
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
