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

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
void fn_801E2424(void); void fn_801E2924(void); void fn_801E30C8(void); void fn_801E31D4(void); void fn_80223708(void);
void fn_802237FC(void); void fn_80223870(void); void fn_80223900(void); void fn_80223B30(void); void fn_80223B80(void);
void fn_80223C60(void); void fn_80223C8C(void); void fn_80223CF4(void); void fn_802241A8(void); void fn_802243D0(void);
void fn_80224554(void); void fn_802248A4(void); void fn_80224C9C(void); void fn_80224CA4(void); void fn_80224CC4(void);
void fn_80224CC8(void); void fn_802250A0(void);
void fn_80224CCC(SbOwner* s);
/* virtual table of the list of skills that can be learned (class SbOwner here; fn_802267D8 builds one): destructor, contains
   and find (rlist.h) of a widget that holds others, two functions of the widget base class, then its own: draw
   (fn_80223CF4), draw of the cursor (fn_802241A8), input (fn_80224554), fn_802248A4, layout (this function), append
   (fn_80223708), remove (fn_802237FC) and clear, place of the cursor (fn_80223900), two empty functions around the
   width of a column (fn_80224CA4), the number of rows in the window, test and draw of an entry (fn_80223B30,
   fn_80223B80), the bar behind the selected row, the frame and the cursor alone (fn_802243D0) */
void* lbl_8038FEB4[25] = {
    0, 0, (void*)fn_802250A0, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_80223CF4, (void*)fn_802241A8, (void*)fn_80224554, (void*)fn_802248A4, (void*)fn_80224CCC,
    (void*)fn_80223708, (void*)fn_802237FC, (void*)fn_80223870, (void*)fn_80223900, (void*)fn_80224CC8,
    (void*)fn_80224CA4, (void*)fn_80224CC4, (void*)fn_80224C9C, (void*)fn_80223B30, (void*)fn_80223B80,
    (void*)fn_80223C60, (void*)fn_80223C8C, (void*)fn_802243D0,
};
}
#endif
extern "C" void fn_80224CCC(SbOwner* s) {
    s->setI(3, 6, s->ow() - 3, s->oh() - 6);
    s->tx = 0x18;
    s->ty = 6;
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new SbBar(s->ih(), s->iw(), s->z(), 0x10);
    s->a4c->a50 = 1;
    fn_801E2F40(s, s->a4c);
}
