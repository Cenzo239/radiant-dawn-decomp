/* fn_80224CCC (0x3D4): sets the inner rectangle and text offset of a list window and (re)builds the scroll bar (0xA4
 * bytes, two arrows) on its right edge. Field names are guesses.
 * Real C++ classes built with `new`; the widget and the scroll bar are the ones of hb_widget.h (x - 0x10).
 * Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88;
 * __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

/* The list window. */
class SbOwner : public HbWidget {
public:
    u8 p40[0xc]; SbBar* a4c;
    virtual int v0C(SbBar*, int);
};

extern "C" void fn_801E2F40(void*, void*);

extern "C" void fn_80224CCC(SbOwner* s) {
    s->setI(3, 6, s->ow() - 3, s->oh() - 6);
    s->tx = 0x18;
    s->ty = 6;
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new SbBar(s->ih(), s->iw(), s->z(), 0x10);
    s->a4c->a50 = 1;
    fn_801E2F40(s, s->a4c);
}
