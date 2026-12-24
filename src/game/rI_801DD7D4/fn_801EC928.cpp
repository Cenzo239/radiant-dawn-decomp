/* fn_801EC928: fn_801EBF00 plus a final `a54 = a26 - 50.0f`.
   Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88;
   __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

class SbOwner : public HbWidget {
public:
    u8 p[0xc]; SbBar* a4c; u8 p50[4]; f32 a54;
    virtual int v0C(SbBar*, int);
};
extern "C" void fn_801E2F40(void*, void*);
extern "C" void fn_801EC928(SbOwner* s) {
    s->setI(4, 4, s->ow() - 4, s->oh() - 4);
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new SbBar(s->ih(), s->iw(), s->a26, 0xc);
    fn_801E2F40(s, s->a4c);
    s->a54 = (f32)s->a26 - 50.0f;
}
