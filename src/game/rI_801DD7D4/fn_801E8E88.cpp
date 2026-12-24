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
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* .data 0x8038CC9C..0x8038CDE8 of the original file, behind the member constant of fn_801E7E1C. Of the functions named here
   only the addresses matter. */
extern "C" {
void fn_801D5884(void); void fn_801D588C(void); void fn_801DD7D4(void); void fn_801DD830(void); void fn_801DD844(void);
void fn_801DDA8C(void); void fn_801DDC0C(void); void fn_801DDC1C(void); void fn_801DDCCC(void); void fn_801E2424(void);
void fn_801E2924(void); void fn_801E2DF0(void); void fn_801E2DF4(void); void fn_801E2DF8(void); void fn_801E2DFC(void);
void fn_801E30C8(void); void fn_801E31D4(void); void fn_801E75B0(void); void fn_801E769C(void); void fn_801E7730(void);
void fn_801E7990(void); void fn_801E7BC0(void); void fn_801E7C10(void); void fn_801E7DA4(void); void fn_801E7DD0(void);
void fn_801E7E1C(void); void fn_801E82D4(void); void fn_801E84FC(void); void fn_801E8680(void); void fn_801E89D4(void);
void fn_801E89E4(void); void fn_801E8A84(void); void fn_801E8CF8(void); void fn_801E8E50(void); void fn_801E8E58(void);
void fn_801E8E78(void); void fn_801E8E7C(void); void fn_801E8E80(void); void fn_801E9270(void); void fn_801E9348(void);
void fn_801E941C(void); void fn_801E97E4(void); void fn_801E9850(void); void fn_801E9858(void); void fn_801E9860(void);
void fn_801E8E88(SbOwner* s);
/* virtual table of the list of the units that can have a bond with a unit (built by fn_80214C00) */
void* lbl_8038CC9C[25] = {
    0, 0,
    (void*)fn_801E9270, /* 08 destructor */
    (void*)fn_801E30C8, /* 0C, 10: remove and find a child (window group) */
    (void*)fn_801E31D4,
    (void*)fn_801E2424, /* 14, 18: drawing state of the window (transform, alpha, shade) */
    (void*)fn_801E2924,
    (void*)fn_801E7E1C, /* 1C draw */
    (void*)fn_801E82D4, /* 20 draw the cursor */
    (void*)fn_801E8680, /* 24 input */
    (void*)fn_801E89D4, /* 28 input of the active window: calls slot 24 */
    (void*)fn_801E8E88, /* 2C insets, height of a row, scroll bar */
    (void*)fn_801E75B0, /* 30 add an entry */
    (void*)fn_801E769C, /* 34 remove an entry */
    (void*)fn_801E7730, /* 38 remove all */
    (void*)fn_801E7990, /* 3C screen position of the cursor */
    (void*)fn_801E8E7C, /* 40 nothing */
    (void*)fn_801E8E58, /* 44 width of a column */
    (void*)fn_801E8E78, /* 48 nothing */
    (void*)fn_801E8E80, /* 4C number of visible rows */
    (void*)fn_801E89E4, /* 50 can the entry be picked? */
    (void*)fn_801E8A84, /* 54 draw one entry */
    (void*)fn_801E7DA4, /* 58 highlight of the selected entry */
    (void*)fn_801E8CF8, /* 5C draw the window behind the entries */
    (void*)fn_801E84FC, /* 60 draw the marked entry */
};
/* virtual table of the plain list of units (built by fn_801F19A0, fn_801F8798, fn_80208C98, ...) */
void* lbl_8038CD00[25] = {
    0, 0,
    (void*)fn_801E9348, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801E7E1C, (void*)fn_801E82D4, (void*)fn_801E8680, (void*)fn_801E89D4, (void*)fn_801E941C,
    (void*)fn_801E75B0, (void*)fn_801E769C, (void*)fn_801E7730, (void*)fn_801E7990, (void*)fn_801E8E7C,
    (void*)fn_801E8E58, (void*)fn_801E8E78, (void*)fn_801E8E50, (void*)fn_801E7BC0, (void*)fn_801E7C10,
    (void*)fn_801E7DA4, (void*)fn_801E7DD0, (void*)fn_801E84FC,
};
/* virtual table of SbBase, the abstract scroll bar (hb_widget.h). The slots 08 (destructor), 2C and 30 are 0: only the
   derived class SbBar (lbl_8038CA88) has functions there. */
void* lbl_8038CD64[13] = {
    0, 0, 0,
    (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924, (void*)fn_801E2DF0,
    (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, 0, 0,
};
/* virtual table of the arrows of a scroll bar (SbArrow of hb_widget.h): its own size (18, 1C) and scale (14) */
void* lbl_8038CD98[13] = {
    0, 0,
    (void*)fn_801E97E4, (void*)fn_801DD7D4, (void*)fn_801DD830, (void*)fn_801E9860, (void*)fn_801E9858,
    (void*)fn_801E9850, (void*)fn_801DDCCC, (void*)fn_801DDC1C, (void*)fn_801DDC0C, (void*)fn_801DD844,
    (void*)fn_801DDA8C,
};
/* message of the allocator of the list nodes (fn_801E75B0); a literal of an inline function, behind the tables */
char lbl_8038CDCC[] = "Memory allocation failure";
}
#endif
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
