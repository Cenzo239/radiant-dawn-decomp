#ifndef RF_HB_PANEL_H
#define RF_HB_PANEL_H
/* The heading at the top right of the base screen (fn_801D2744 makes it, fn_801D5740 draws it): a plain widget with a
   class table of its own, lbl_8038BD90 in rR_80175E5C/fn_801D41FC.cpp. The class is in a header because the table has to
   keep the compiler's name for it, __vt__7HbPanel, in the merged source, where each file has a namespace of its own. */
#include "game/helpbar.h"

class HbPanel : public HbWidget {
public:
    virtual void v0();
    HbPanel() : HbWidget(0x1ae, 0x24, 0x260, 0x38, 0xb2, 0x14, 0x320, 0x10) {}
};

#endif
