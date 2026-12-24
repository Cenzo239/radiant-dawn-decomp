/* fn_801E941C: sets the insets and text origin and rebuilds the scroll bar at the inner right edge.
   Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88;
   __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

class SbOwner : public HbWidget {
public:
    u8 p[0xc]; SbBar* a4c;
    virtual int v0C(SbBar*, int);
};
extern "C" void fn_801E2F40(void*, void*);
extern "C" void fn_801E941C(SbOwner* s) {
    s->setI(0x22, 0x1c, s->ow() - 0x22, s->oh() - 0x20);
    s->tx = 0x18;
    s->ty = 7;
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    /* The width is written out here: through iw() it swaps registers with the depth. */
    s->a4c = new SbBar(s->ih(), (s16)(s->ix1 - s->ix0), s->a26, 0);
    fn_801E2F40(s, s->a4c);
}
