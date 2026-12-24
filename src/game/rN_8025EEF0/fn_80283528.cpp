/* EXACT (round 23a): fn_80283528 and fn_802836C0, from equiv/fn_80283528.cpp; the setPos coordinates are read into y then x locals before the inline call (load order) */
/* (older header, kept for history)  r19: copied from wip/fn_80283528.cpp; `sched` level (same instructions per basic block, order differs). */
/* (older header, kept for history)  fn_80283528 12 words, fn_802836C0 4 words: scheduling only, the loads of the x position and the duration constant come out in the other order. */
/* Confirm dialog (lbl_80430920): open and input */
#include "game/rN_8025EEF0/confirm_dialog.h"

extern "C" {

void fn_802828B4(Dlg* d, char** msg, int icon, s16 sel);
void fn_80253EE4(const char* s, f32 v);

/* Slide the cursor to (x, y) in d frames; 0: put it there */
static inline void setPos(Dlg* c, int y, int d, int x) {
    c->m6 = c->cx;
    c->m8 = c->cy;
    c->mA = x;
    c->mC = y;
    c->max = d;
    c->cnt = d;
    if (d == 0) {
        c->cx = x;
        c->cy = y;
    }
    c->fl |= 1;
}

void fn_80283528(void) {
    int z = 0;
    lbl_804CC0CC = z;
    switch (lbl_804CC0CA) {
    case 0:
    case 1:
        fn_802828B4(&lbl_80430920, lbl_804CC0B0, lbl_804CC0C8, 0);
        break;
    case 2:
    case 3:
        fn_802828B4(&lbl_80430920, lbl_804CC0B0, lbl_804CC0C8, 1);
        if (lbl_804CC0C4 == 0) {
            { int y = lbl_80430920.m22; int x = lbl_80430920.m20; setPos(&lbl_80430920, y, z, x); }
        } else if (lbl_804CC0C4 == 1) {
            { int y = lbl_80430920.m26; int x = lbl_80430920.m24; setPos(&lbl_80430920, y, z, x); }
        }
        break;
    }
    if (lbl_804CC0C8 != 0) {
        fn_80253EE4("SFX_SYS_SAVE_ERROR1", 0.0f);
    }
}

void fn_802836C0(void* p) {
    u32 k = lbl_804CB5B8->v48();
    switch (lbl_804CC0CA) {
    case 0:
        if (k & 0x400) {
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            lbl_804CC0CC = 3;
            lbl_80430920.state = 300;
            lbl_80430920.fl = 0;
            fn_80083B78(p);
        }
        break;
    case 1:
        break;
    case 2:
    case 3:
        if (k & 0x400) {
            if (lbl_804CC0C4 == 0) {
                if (lbl_804CC0B8 != 0) {
                    fn_80253EE4(lbl_804CC0B8, 0.0f);
                }
                lbl_804CC0CC = 1;
            } else if (lbl_804CC0C4 == 1) {
                if (lbl_804CC0BC != 0) {
                    fn_80253EE4(lbl_804CC0BC, 0.0f);
                }
                lbl_804CC0CC = 2;
            }
            lbl_80430920.state = 300;
            lbl_80430920.fl = 0;
            fn_80083B78(p);
        } else if ((k & 0x800) && lbl_804CC0CA == 2) {
            if (lbl_804CC0C0 != 0) {
                fn_80253EE4(lbl_804CC0C0, 0.0f);
            }
            lbl_804CC0CC = 4;
            lbl_80430920.state = 300;
            lbl_80430920.fl = 0;
            fn_80083B78(p);
        } else {
            if (k & 0x100001) {
                if (lbl_804CC0C4 == 1) {
                    fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f);
                }
                lbl_804CC0C4 = 0;
                { int y = lbl_80430920.m22; int x = lbl_80430920.m20; setPos(&lbl_80430920, y, 4, x); }
            }
            if (k & 0x200002) {
                if (lbl_804CC0C4 == 0) {
                    fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f);
                }
                lbl_804CC0C4 = 1;
                { int y = lbl_80430920.m26; int x = lbl_80430920.m24; setPos(&lbl_80430920, y, 4, x); }
            }
        }
        break;
    }
}

}
