/* fn_8019FF0C: clips what follows to the inside of the help window; fn_8019FFD4: draws the window, every frame. */
#include "game/rF_8017F400/u_8019FF0C.h"

extern "C" {

extern void fn_803080DC(u32, u32, u32, u32); /* GXSetScissor */

void fn_8019FF0C(void) {
    HelpWin* w = &lbl_8041EB20;
    f32 c, b, a;
    c = w->w;
    b = w->winY;
    a = w->winX;
    fn_803080DC(8.0f + a, 8.0f + b, c - 16.0f, w->h - 8.0f);
}

void fn_8019FFD4(void* proc) {
    fn_8019FFE4(&lbl_8041EB20, proc);
}

}
