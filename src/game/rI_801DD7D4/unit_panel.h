#ifndef RI_UNIT_PANEL_H
#define RI_UNIT_PANEL_H
/* The unit panel of the item pages (id 0x86, 0x4C bytes, vtable lbl_8038FB98) as a real C++ class.

   It lives in a header because its vtable is in the DOL: in a merged link unit every per-function file has a
   namespace of its own, so a class a file defines for itself refers to a vtable name nothing defines
   (__vt__Q26tu_f119UnitPanel). Callers map the compiler's names to the original labels with a .symbols.json:
     {"__vt__8HbWidget": "lbl_8038CB1C", "__vt__9UnitPanel": "lbl_8038FB98", "__nw__FUl": "fn_80079150"}
   Names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/helpbar.h"

/* `used` is a count of the unit's container at 0x12c, -1 without a unit. */
class UnitPanel : public HbWidget {
public:
    f32 used; void* unit; void* item;
    virtual void v0();
    UnitPanel() : HbWidget(0x191, 0x45, 0x297, 0x13b, 0x106, 0xf6, 0x1b8, 0x10) {
        used = -1.0f;
        unit = NULL;
        item = NULL;
        ((VO0N*)this)->v2C();
    }
};
#endif
