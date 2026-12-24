#ifndef GAME_HELPBAR_H
#define GAME_HELPBAR_H
/* The help-bar widget (0x68 bytes, vtable lbl_8038C1C0) as a real C++ class hierarchy.

   Only this shape reproduces the inlined constructor's register colours in its ~30 callers:
   - HbWidget is the polymorphic widget base (vtable lbl_8038CB1C, 0x40 bytes, same layout as WF in
     rI_801DD7D4/fn_wf.h); the vptr sits at 0 because the root HbObj is an empty polymorphic class.
   - HbTextWidget adds a 16-byte string with short-string storage at 0x40 (destructor fn_801D5D54 tests
     bit 31 of 0x40 and frees 0x48; fn_801D5BB0 reads the short length from the byte at 0x40). Its
     constructor zeroes the four words in a loop. Its own vtable is dead (stored and overwritten).
   - HbHelpBar stores its vptr after HbTextWidget's members, which is what the original does.
   Callers must map the compiler vtables to the original labels with a .symbols.json:
     {"__vt__8HbWidget": "lbl_8038CB1C", "__vt__9HbHelpBar": "lbl_8038C1C0", "__nw__FUl": "fn_80079150"}
   Field names are guesses. */
/* Standalone: plain C types, so any region can include it next to its own types.h. */

void* operator new(unsigned long);

class HbStr {
public:
    unsigned long w[4];
    HbStr() { for (int i = 0; i < 4; i++) w[i] = 0; }
};

#include "game/rI_801DD7D4/hb_widget.h"
class HbTextWidget : public HbWidget {
public:
    HbStr s; unsigned char a50; float a54; short a58, a5a, a5c, a5e;
    virtual void v0();
    HbTextWidget(short x0_, short y0_, short x1_, short y1_, short ix1_, short iy1_, short a26_, int fl)
        : HbWidget(x0_, y0_, x1_, y1_, ix1_, iy1_, a26_, fl) {
        a50 = 1;
        a5a = 0; a5e = 0;
    }
};

class HbHelpBar : public HbTextWidget {
public:
    int a60; const char* a64;
    virtual void v0();
    /* a26 is 0x78 in region I and 0x316 in region C2 */
    HbHelpBar(short a26_ = 0x78) : HbTextWidget(0, 400, 0x260, 0x1c0, 0x260, 0x30, a26_, 0x10) {
        a60 = 0; a64 = 0;
        a58 = 0x30; a5c = 0x30;
        a54 = 0.75f;
    }
};

#endif
