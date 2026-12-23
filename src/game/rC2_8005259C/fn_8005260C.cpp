/* fn_8005260C: set the text colour of the menu command the cursor remembers
 * (proposed name: setRememberedCommandColor). lbl_804CB3F8 holds the menu's kind; 0x33 has its own
 * cursor slot and colour.
 * The arms of both conditionals are enum constants: with plain integers the compiler turns the
 * selection into arithmetic, with enums it keeps `li; bne; li` inside the argument list. */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

enum CursorSlot { CURSOR_SLOT_0 = 0, CURSOR_SLOT_3 = 3 };
enum TextColor { TEXT_COLOR_6 = 6, TEXT_COLOR_7 = 7 };

extern "C" void fn_8005260C(Cmd0* c) {
    u8* slot = (u8*)fn_80062A9C(&lbl_803CAB38, lbl_804CB3F8 == 0x33 ? CURSOR_SLOT_0 : CURSOR_SLOT_3);
    if (slot) {
        u8 id = slot[4];
        if (id == (u8)c->v58()) {
            Color4 col = *fn_800CD204(lbl_804CB3F8 == 0x33 ? TEXT_COLOR_7 : TEXT_COLOR_6);
            fn_80080508(&col);
        }
    }
}
