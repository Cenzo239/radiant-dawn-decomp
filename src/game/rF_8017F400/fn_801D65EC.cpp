/* The loaders of the window sheets (fn_801D5DFC, fn_801D5EC8, fn_801D5F7C) and fn_801D65EC, one of the functions that
 * draw a sprite. */
#include "game/rR_80175E5C/u_801D5DC4.h"

extern "C" {
int fn_801D09F0(); /* wide screen? */
void fn_800068EC(void** sheet, const char* path, int mode);
void fn_8023F1A0(const char* path, int mode);
int fn_8023F880(const char* path);
void fn_800E24F8(const char* model);

/* The names in these functions are one pool (.rodata 0x8036ECF8). */
#pragma pool_strings on
#pragma readonly_strings on

/* Loads the sheets for their first user (fn_801D607C releases them). */
void fn_801D5DFC() {
    if (lbl_804CBE0C++ == 0) {
        s8 lang = fn_8024BC94()->lang;
        fn_800068EC(&lbl_804CBDF8, lbl_8038C1F0[lang][fn_801D09F0()], 0x2080);
        fn_800068EC(&lbl_804CBDFC, "window/base_card.tpl", 0x2080);
        fn_800068EC(&lbl_804CBE00, "window/talk.tpl", 0x2080);
        fn_800068EC(&lbl_804CBE04, lbl_8038C228[(s8)fn_8024BC94()->lang], 0x2080);
        fn_800068EC(&lbl_804CBE08, "window/scrollbar.cms", 0x2080);
    }
}

/* Requests their files and the models of the two arrows ahead of time. */
void fn_801D5EC8() {
    s8 lang = fn_8024BC94()->lang;
    fn_8023F1A0(lbl_8038C1F0[lang][fn_801D09F0()], 0x2080);
    fn_8023F1A0("window/base_card.tpl", 0x2080);
    fn_8023F1A0("window/talk.tpl", 0x2080);
    fn_8023F1A0(lbl_8038C228[(s8)fn_8024BC94()->lang], 0x2080);
    fn_8023F1A0("window/scrollbar.cms", 0x2080);
    fn_800E24F8("EID_ARROW1");
    fn_800E24F8("EID_ARROW3");
}

/* Are the files of the sheets there? */
#pragma use_lmw_stmw on
int fn_801D5F7C() {
    int r = 0, d = 0, c = 0, b = 0;
    s8 lang = fn_8024BC94()->lang;
    if (fn_8023F880(lbl_8038C1F0[lang][fn_801D09F0()]) != 0 && fn_8023F880("window/base_card.tpl") != 0) b = 1;
    if (b != 0 && fn_8023F880("window/talk.tpl") != 0) c = 1;
    if (c != 0 && fn_8023F880(lbl_8038C228[(s8)fn_8024BC94()->lang]) != 0) d = 1;
    if (d != 0 && fn_8023F880("window/scrollbar.cms") != 0) r = 1;
    return r;
}
#pragma use_lmw_stmw off
}

/* fn_801D65EC: draw a gradient-coloured textured quad (render flags fl | 2) at (x, y) with the size
 * of src and corner colours g[0..3]. Flip bit 0 mirrors horizontally (swapping the top colour pair),
 * bit 1 vertically (swapping the bottom pair), bits 8/9 call fn_80080690/fn_800806E0.
 * With copy propagation on, the addresses of fn_80080940's four colour copies are set up first to
 * last; the original sets them up last to first, as this function does with it off. The swap reads
 * its second colour through a pointer taken after the first one is saved, which forms the operands
 * of the first self-assignment check in the original order. */
#pragma push
#pragma opt_propagation off
static inline void SwapColor(Color& a, Color& b) {
    u32 t = *(u32*)&a; /* the original copies a word here and bytes everywhere else */
    const Color* p = &b;
    a = *p;
    b = *(Color*)&t;
}

extern "C" void fn_801D65EC(int x, int y, int fl, Rect* src, const Color* g, int flip) {
    fn_8007E154();
    fn_8007E174(0, fl | 2);
    fn_8007E164();
    Color c0 = g[0];
    Color c1 = g[1];
    Color c2 = g[2];
    Color c3 = g[3];
    fn_800800D4(3);
    fn_80080388(x, y, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    if (flip & 1) {
        fn_80080494();
        SwapColor(c0, c1);
    }
    if (flip & 2) {
        fn_800804B4();
        SwapColor(c2, c3);
    }
    fn_80080578(0);
    if (flip & 0x100) fn_80080690();
    if (flip & 0x200) fn_800806E0();
    fn_80080940(c0, c1, c2, c3);
    fn_80080308();
}
#pragma pop
