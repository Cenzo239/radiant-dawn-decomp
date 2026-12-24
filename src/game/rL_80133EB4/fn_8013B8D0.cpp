#include "game/rL_80133EB4/map3d.h"
#include "game/rL_80133EB4/u_80134140.h"
#pragma auto_inline off
struct Wx { u8 pad[0x31]; u8 x31; };
struct MA { u8 pad[0x18]; Wx* x18; };
extern "C" {
extern void fn_80146BAC(Wx*, int);
extern void fn_80146B40(Wx*);
void fn_8013B8D0(MA* m) {
    Wx* w = m->x18;
    if (w) {
        int cur = lbl_804CB834[0];
        if (cur != w->x31) fn_80146BAC(w, cur);
        fn_80146B40(w);
    }
}
}
