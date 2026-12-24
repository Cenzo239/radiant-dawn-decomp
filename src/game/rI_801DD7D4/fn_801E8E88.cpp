/* fn_801E8E88: lays out the item grid (insets, text origin, 0x1c row height) and rebuilds its scroll bar.
   Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88;
   __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

class SbOwner : public HbWidget {
public:
    u8 p[0xc]; SbBar* a4c; u8 p50[0xc]; s16 a5c, a5e;
    virtual int v0C(SbBar*, int);
};
extern "C" void fn_801E2F40(void*, void*);
extern "C" void fn_801E8E88(SbOwner* s) {
    s->setI(2, 5, s->ow() - 2, s->oh() - 5);
    s->tx = 0x18;
    s->ty = 0xc;
    s->a5e = 0x1c;
    s->a5c = 1;
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new SbBar(s->ih(), s->iw(), s->a26, 0x18);
    s->a4c->a50 = 1;
    fn_801E2F40(s, s->a4c);
}
