/* fn_801EBF00: rebuilds the scroll bar (0xA4 widget with two arrows) along the right edge of a list widget.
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
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* .data 0x8038CED8: virtual table of the item list of the sell screen, with a page for each of eight categories (SellList
   in sell_list.h; fn_80202344 builds it). Of the functions named here only the addresses matter. */
extern "C" {
void fn_801E2424(void); void fn_801E2924(void); void fn_801E30C8(void); void fn_801E31D4(void); void fn_801EBC9C(void);
void fn_801EBCF4(void); void fn_801EBE0C(void); void fn_801EBE14(void); void fn_801EBE28(void); void fn_801EBED0(void);
void fn_801EBEDC(void); void fn_801EBEF0(void); void fn_801EC2BC(void); void fn_801ECE40(void); void fn_801ECF94(void);
void fn_801ED010(void); void fn_801ED0E8(void); void fn_801ED20C(void); void fn_801ED290(void); void fn_801ED8FC(void);
void fn_801EDC18(void); void fn_801EDE3C(void);
void fn_801EBF00(SbOwner* s);
void* lbl_8038CED8[25] = {
    0, 0,
    (void*)fn_801EC2BC, /* 08 destructor */
    (void*)fn_801E30C8, /* 0C, 10: remove and find a child (window group) */
    (void*)fn_801E31D4,
    (void*)fn_801E2424, /* 14, 18: drawing state of the window (transform, alpha, shade) */
    (void*)fn_801E2924,
    (void*)fn_801ED290, /* 1C draw */
    (void*)fn_801ED8FC, /* 20 draw the cursor */
    (void*)fn_801EDC18, /* 24 input */
    (void*)fn_801EDE3C, /* 28 input of the active window: slot 24, then slot 28 of the children */
    (void*)fn_801EBF00, /* 2C inner rectangle and scroll bar */
    (void*)fn_801EBEF0, /* 30 show a page */
    (void*)fn_801EBED0, /* 34 the page shown */
    (void*)fn_801EBEDC, /* 38 show the page the last list was on */
    (void*)fn_801EBE14, /* 3C width of a row */
    (void*)fn_801EBE0C, /* 40 height of a row */
    (void*)fn_801ECE40, /* 44 the page an item goes to */
    (void*)fn_801ECF94, /* 48 screen position of the cursor */
    (void*)fn_801ED010, /* 4C add an item */
    (void*)fn_801ED0E8, /* 50 can the item be picked? */
    (void*)fn_801EBCF4, /* 54 draw one item */
    (void*)fn_801ED20C, /* 58 highlight of the selected row */
    (void*)fn_801EBC9C, /* 5C draw the window behind the rows */
    (void*)fn_801EBE28, /* 60 flip to another page */
};
}
#endif
extern "C" void fn_801EBF00(SbOwner* s) {
    s->setI(4, 4, s->ow() - 4, s->oh() - 4);
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new SbBar(s->ih(), s->iw(), s->a26, 0xc);
    fn_801E2F40(s, s->a4c);
}
