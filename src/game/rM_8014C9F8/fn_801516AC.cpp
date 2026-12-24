/* fn_801516AC: step of the "E_TalkScroller" process of the talk window (lbl_80386E1C): moves the text up; when the talk
   is skipped, drops the top line or all of them at once and ends.
   WinClearI is WinClear of u_80150AC0.h with the loop index as its first parameter: i is coloured before w (i r4, w r5).
   A local i, or the parameters the other way round, gives w r4 / i r5. */
#include "game/rM_8014C9F8/u_80150AC0.h"
#pragma auto_inline off

static inline void WinClearI(int i, Win* w) {
    for (; i < w->rows; i++) {
        if (w->lines[i] != NULL) {
            w->lines[i]->clear();
        }
    }
    w->head = 0;
    w->tail = 0;
    w->reveal = 0;
}

extern "C" {

void fn_801516AC(WinFade* f) {
    fn_8014D220(&lbl_804CB878);
    if ((lbl_804CB700.has(3)) || (lbl_804CB878.has(0x400))) {
        if (f->c != 0) {
            WinClearI(0, f->win);
        } else {
            WinNext(f->win);
        }
        fn_80081A90(f);
    } else {
        f->win->reveal = fn_8017F68C(0, f->a, 0.0f, f->sleep, f->b);
    }
}

}
