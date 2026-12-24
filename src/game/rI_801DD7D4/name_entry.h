#ifndef RI_NAME_ENTRY_H
#define RI_NAME_ENTRY_H
/* The text line of the name entry window (id 0x80, 0x80 bytes, vtable lbl_80390468) as a real C++ class.

   It lives in a header because its vtable is in the DOL: in a merged link unit every per-function file has a
   namespace of its own, so a class a file defines for itself refers to a vtable name nothing defines
   (__vt__Q25tu_f05Tab80). Callers map the compiler's names to the original labels with a .symbols.json:
     {"__vt__8HbWidget": "lbl_8038CB1C", "__vt__5Tab80": "lbl_80390468", "__nw__FUl": "fn_80079150"}
   Names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/hb_widget.h"

/* ch: the characters (fn_8022B758 sets them, fn_8022BCA0 draws them); cur: the cursor's character; curX, curY: its
   drawn position, -0x8000 until it is placed (fn_8022BE9C); a7c: something drawn to the left of the text, or 0. */
class Tab80 : public HbWidget {
public:
    char ch[13][4]; s16 cur, curX, curY; int a7c;
    virtual void v0();
    Tab80(s16 z) : HbWidget(0x62, -0x1c, 0x104, 0x20, z - 5, 0x10) {
        cur = 0;
        curX = -0x8000;
        curY = -0x8000;
        a7c = 0;
        ((VO0N*)this)->v2C();
    }
};
#endif
