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
#include "game/rS_8023FD30/talk_list.h" /* Strip40 */
#pragma auto_inline off
#pragma inline_max_size(20000)

/* The talk list window. */
class TalkList : public HbWidget {
public:
    u8 p40[0xc]; Strip40* a4c; SbBar* a50;
    virtual int v0C(void*, int);
};

extern "C" void fn_801E2F40(void*, void*);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
/* list */
void fn_801E2424(void), fn_801E2924(void), fn_801E30C8(void), fn_801E31D4(void), fn_80240814(void), fn_802409E4(void);
void fn_80240C70(void), fn_80240CD8(void), fn_802410C0(void), fn_802412A8(void), fn_802414B4(void), fn_80241A00(void);
/* row */
void fn_8024043C(void), fn_80240444(void), fn_80241B38(void), fn_80241B44(void), fn_80241B50(void), fn_80241B5C(void);
void fn_80241BA8(void);
/* strip */
void fn_801D5884(void), fn_801D588C(void), fn_801E2DF4(void), fn_801E2DF8(void), fn_801E2DFC(void), fn_80240258(void);
void fn_802402B0(void), fn_802419AC(void), fn_80241B68(void);
void fn_802414C4(TalkList* s);

/* The class tables of this file: two zero words, then the virtual functions, with the offset of their slot */
void* lbl_80390EF4[15] = { /* the list; fn_80241F3C builds it */
    0, 0,
    (void*)fn_80241A00, /* 0x08 destructor */
    (void*)fn_801E30C8, /* 0x0C removes a child */
    (void*)fn_801E31D4, /* 0x10 finds a child by its id */
    (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_80240CD8, /* 0x1C draw */
    (void*)fn_802410C0, /* 0x20 draw the cursor */
    (void*)fn_802412A8, /* 0x24 input */
    (void*)fn_802414B4, /* 0x28 the same as 0x24 */
    (void*)fn_802414C4, /* 0x2C layout */
    (void*)fn_80240814, /* 0x30 position of the cursor */
    (void*)fn_802409E4, /* 0x34 draw a row */
    (void*)fn_80240C70, /* 0x38 draw the frame */
};
void* lbl_80390F30[9] = { /* ConvItem, a row; the functions read its info record */
    0, 0,
    (void*)fn_80241BA8, /* 0x08 destructor */
    (void*)fn_80241B5C, /* 0x0C message id of the name */
    (void*)fn_80241B50, (void*)fn_80241B44,
    (void*)fn_80241B38, /* 0x18 importance, one to three stars */
    (void*)fn_8024043C, /* 0x1C its condition holds */
    (void*)fn_80240444, /* 0x20 it has taken place */
};
void* lbl_80390F54[13] = { /* Strip40, the headings */
    0, 0,
    (void*)fn_80241B68, /* 0x08 destructor */
    (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_802402B0, /* 0x1C draw */
    (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC,
    (void*)fn_802419AC, /* 0x2C layout */
    (void*)fn_80240258, /* 0x30 draw the frame */
};
}
#endif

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
