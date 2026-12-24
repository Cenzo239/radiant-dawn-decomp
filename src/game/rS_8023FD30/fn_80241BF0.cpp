/* fn_80241BF0 (0x2E0): talk list ("ask whom") window: adds its title strip (0x50 widget, id 0x80) and the help bar
 * (0x68 widget, id -0x1000), enables the help bar's second line in the two special modes and sets its message.
 * Same shape as rI fn_80213B4C. Like the original, it writes to both new objects even if the allocation failed.
 * Strings in lbl_803728A8: +0 "MESS_INFO_ASK_WHOM", +0x13 "", +0x14 "MESS_INFO_HELP01". Field names are guesses.
 * Exact, from wip/fn_80241BF0_hb.cpp (18 words, r30/r31 swapped throughout). Lever: the window has to be coloured
 * before the title, so both are own locals in that order: a cast copy of the parameter, then the title as a plain
 * struct. Each one alone still gives 18 words, and so does the cast copy with the title as a real class and `new`.
 * Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__9HbHelpBar = lbl_8038C1C0; __nw__FUl = fn_80079150. */
#include "game/helpbar.h"
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off

extern "C" {
extern u8 lbl_8038CA50[], lbl_8038CA18[];
extern char lbl_803728A8[];
void* fn_801E5640(void*, int, int);
int fn_80058718(void);
int fn_8002460C(void);
}

/* Title strip: base vtable lbl_8038CA50, final vtable lbl_8038CA18; both constructors call vtable slot +0x2C. */
struct WA { WF w; void* a40; s16 a44; u8 a46; };

static inline void setHelp(void* s, char* const& str) {
    HbHelpBar* h = (HbHelpBar*)fn_801E5640(s, -0x1000, 0);
    if (h != NULL) h->a64 = str;
}

extern "C" void fn_80241BF0(void* p) {
    WF* s = (WF*)p;
    WA* a = (WA*)fn_80079150(0x50);
    if (a != NULL) {
        wfInit(&a->w, 0x10, 0x13, 0x250, 0x3b, 0x240, 0x28, 0x1fe, 0x10);
        a->w.vt = lbl_8038CA50;
        a->a40 = 0;
        a->a44 = 0x20;
        a->a46 = 0;
        ((VO0N*)a)->v2C();
        a->w.vt = lbl_8038CA18;
        ((VO0N*)a)->v2C();
    }
    a->w.a28 = 8;
    a->w.id = 0x80;
    a->a40 = lbl_803728A8;
    fn_801E5448(s, a);

    HbHelpBar* b = new HbHelpBar;
    int one = 1;
    b->id = -0x1000;
    b->s.w[3] = one;
    b->a64 = lbl_803728A8 + 0x13;
    b->flags |= 0x10;
    b->a60 = 0;
    b->a28 = 8;
    fn_801E5448(s, b);
    if (fn_80058718() != 0 && fn_8002460C() != 0) {
        HbHelpBar* h = (HbHelpBar*)fn_801E5640(s, -0x1000, 0);
        if (h != NULL) h->a60 = one;
    }
    setHelp(s, lbl_803728A8 + 0x14);
}
