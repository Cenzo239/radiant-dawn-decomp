/* fn_802828B4: set up the confirm dialog from two message ids. Exact. Proposed name: ConfirmDialog_Init.
 * Replaces both ids by their texts, splits them into lines, sizes the window to fit and places it with its YES/NO
 * labels. From the label widths on it is the same code as fn_80282D00.
 *
 * Shape notes:
 * - msg is char** and the scan pointer const char*. With one type for both, or with the null test on s, the compiler
 *   merges two of the copies of the text pointer (msg[i], s, start) and orders the block before the loop differently
 *   (2 or 3 words).
 * - resetCursor is inferred: every store in it is overwritten, so it leaves no instructions. Some zero must be stored
 *   before the 1 of fl; without it the registers of the constants 0, 1 and -1000 rotate (12 words). */
#include "game/rN_8025EEF0/confirm_dialog.h"

extern "C" {

void* memset(void* p, int v, u32 n);
void* memcpy(void* d, const void* s, u32 n);
int fn_800CA3DC(const char* s, int a, f32 v);                /* text width */

/* The script of the dialog's process (fn_8028392C and fn_802839C4 start it): 0x2003 name, 0x1008 ends another process of
   this script, 0x2004 called when it ends, 0x100A wait n frames, 0x200F call, 0x2005 called every frame, 0x201A called
   every frame until it ends the loop, 0x1001 label (0x3E7; see fn_80283A58), 0 end. */
void fn_80283528(void);
void fn_8028366C(void);
void fn_80283688(void);
void fn_802836C0(void* p);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off /* the name stands alone, in front of the pool */
#pragma readonly_strings on
void* lbl_80392C18[16] = {
    (void*)0x2003, (void*)"E_SysMessWin", (void*)0x1008,
    (void*)0x2004, (void*)fn_8028366C, (void*)0x100A,
    (void*)0x200F, (void*)fn_80283528, (void*)0x2005, (void*)fn_80283688, (void*)0x5100A,
    (void*)0x201A, (void*)fn_802836C0,
    (void*)0x3E71001, (void*)0x5100A, 0,
};
#pragma pop
#endif

static inline void resetCursor(Dlg* d) {
    d->fl = 0;
    d->cx = d->cy = 0;
    d->m6 = d->m8 = 0;
    d->mA = d->mC = 0;
    d->max = d->cnt = 0;
}
static inline u16 hasLabels(Dlg* d) { return (d->st >> 1) & 1; }

void fn_802828B4(Dlg* d, char** msg, int icon, s16 sel) {
    int i;
    const char* start;
    int n;
    int k;
    const char* s;
    int y;
    s16 labelY;
    int iconH;
    int x;
    s16 gap;
    int yesW;
    int noW;

    memset(d, 0, sizeof(Dlg));
    resetCursor(d);
    d->fl = 1;
    d->cy = d->m8 = d->mC = -1000;
    d->cx = d->m6 = d->mA = -1000;
    d->max = d->cnt = 0;
    d->state = 100;
    d->sel = sel;
    d->w = 200;
    if (icon) d->st |= 4;
    switch (d->sel) {
    case 0:
        break;
    case 1:
        d->st |= 2;
        break;
    }

    /* split each text into lines and keep the widest */
    for (i = 0; i < 2; i++) {
        msg[i] = (char*)fn_800D0864(msg[i]);
        s = msg[i];
        n = 0;
        start = s;
        k = 0;
        if (msg[i] == 0) continue;
        for (;;) {
            if (*s == 0 || *s == '\n') {
                if (n > 0) memcpy(d->line[i][k], start, n);
                d->line[i][k][n] = 0;
                {
                    f32 w = fn_800CA3DC(d->line[i][k], -1, 1.0f);
                    if (w > d->w) d->w = w;
                }
                k++;
                if (*s == 0) break;
                s++;
                n = 0;
                start = s;
            } else {
                s++;
                n++;
            }
        }
        d->nline[i] = k;
    }

    {
        d->w += 0x18;
        int iconSpace = (d->st & 4) ? 0x28 : 0;
        int labelSpace = hasLabels(d) ? 0x1A : 0;
        int h = d->nline[0] * 0x14 + (d->nline[1] ? d->nline[1] * 0x14 + 8 : 0);
        h += labelSpace;
        d->h = h + (iconSpace + 0x20);
    }

    yesW = (s16)fn_800CA3DC(fn_800D0864("FM_YES"), -1, 1.0f);
    noW = (s16)fn_800CA3DC(fn_800D0864("FM_NO"), -1, 1.0f);
    iconH = (d->st & 4) ? 0x28 : 0;
    switch (d->sel) {
    case 0:
    case 1:
        x = (0x260 - d->w) / 2;
        d->dx = x;
        y = (0x1E0 - d->h) / 2;
        d->dy = y;
        gap = (d->w - yesW - noW) / 3;
        d->m20 = x + gap;
        labelY = y + iconH + 0x12 + d->nline[0] * 0x14;
        d->m24 = x + yesW + gap * 2;
        d->m22 = labelY;
        d->m26 = labelY;
        break;
    }
    slideCursor(d);
}

}
