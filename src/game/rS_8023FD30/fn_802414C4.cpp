/* fn_802414C4 (0x4E8): talk list window. Sets its inner rectangle and text offset, then rebuilds the title strip (0x40
 * bytes, +0x4C) and the scroll bar with its two arrows (0xA4 bytes, +0x50). Field names are guesses.
 * Real C++ classes built with `new`; the base class and the scroll bar are rI_801DD7D4/hb_widget.h's. The bar takes the
 * window's full inner height as an s16 and subtracts 0x20 itself: with `int h`, or with the subtraction at the call, h
 * and z swap r10/r11.
 * Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88,
 * __vt__7Strip40 = lbl_80390F54; __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

/* Title strip above the list (0x40 bytes, no fields of its own). */
class Strip40 : public HbWidget {
public:
    virtual void v0();
    Strip40(s16 z) : HbWidget(0x1a, -0xf, 0x170, 0x18, z - 5, 0x10) { ((VO0N*)this)->v2C(); }
};

/* The talk list window. */
class TalkList : public HbWidget {
public:
    u8 p40[0xc]; Strip40* a4c; SbBar* a50;
    virtual int v0C(void*, int);
};

extern "C" void fn_801E2F40(void*, void*);

extern "C" void fn_802414C4(TalkList* s) {
    s->setI(6, 3, s->ow() - 6, s->oh() - 3);
    s->tx = 0x10;
    s->ty = 0x18;

    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new Strip40(s->z());
    fn_801E2F40(s, s->a4c);

    if (s->a50 != NULL) s->v0C(s->a50, 0);
    s->a50 = new SbBar(s->ih(), s->iw(), s->z(), 0x10, 0x18, 0x20);
    fn_801E2F40(s, s->a50);
}
