#ifndef RI_CARD_WIDGET_H
#define RI_CARD_WIDGET_H
/* One card of the five-card selector fn_8021C31C sets up (0x4C bytes, vtable lbl_8038F868). In a header because the
   vtable is in the DOL: inside the namespace a merged link unit gives fn_8021C31C.cpp its name would have no
   definition. Field names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/hb_widget.h"

class CardW : public HbWidget {
public:
    s8 a40;    /* row in the card table */
    f32 a44;
    void* a48;
    virtual void v0();
    CardW(s16 x, s16 z) : HbWidget(x, 0, 0x78, 0xb6, z - 1, 0x10) {
        a40 = -1;
        a44 = 0.0f;
        a48 = operator new(0xc);
        ((VO0N*)this)->v2C();
    }
};
#endif
