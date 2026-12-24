#ifndef RI_SHOP_INFO_H
#define RI_SHOP_INFO_H
/* The box with the names of a shop and of its keeper (0x48 bytes), as a real C++ class. Its functions and its virtual
   table (lbl_8038E070, in fn_802007E4.cpp) belong to 0x802007A8..0x802020AC; the constructor is inline, in the screens.
   It lives in a header because the table is defined in another link unit: a class of a merged unit's file would refer to
   it by a name of its own (__vt__Q25tu_f011HbInfoPanel). Callers map the compiler's name to the original label with a
   .symbols.json: {"__vt__11HbInfoPanel": "lbl_8038E070"}. Class and member names are guesses. */
#include "game/rI_801DD7D4/hb_widget.h"

class HbInfoPanel : public HbWidget {
public:
    const char* shop; const char* keeper; /* the first and the second line */
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); /* +0x2C: sets the inner rectangle */
    HbInfoPanel() : HbWidget(0x14, 0x13c, 0xe4, 0x18c, 0xd0, 0x50, 0x46, 0x10) {
        shop = 0;
        keeper = 0;
        v9();
    }
};
#endif
