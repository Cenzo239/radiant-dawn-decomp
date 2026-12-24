#include "game/auto/m2c_prelude.h"
#include "game/rN_8025EEF0/dead_count.h"
extern u8 lbl_803CAB38[0x988];

/* Dead count screen: while it stands still, take over the number of the save data and start the change to it */
void fn_80280990(void) {
    if ((lbl_804CC0A8->m12 == 8) && (lbl_804CC0A8->m16 == 0)) {
        lbl_804CC0A8->m0 = lbl_804CC0A8->m2;
        lbl_804CC0A8->m2 = (s16) (M2C_FIELD(lbl_803CAB38, s16 *, 0xC4) + M2C_FIELD(lbl_803CAB38, s16 *, 0xC6) + (M2C_FIELD(lbl_803CAB38, s16 *, 0xC0) + M2C_FIELD(lbl_803CAB38, s16 *, 0xC2)));
        if (lbl_804CC0A8->m0 != lbl_804CC0A8->m2) {
            lbl_804CC0A8->m16 = 0x20;
        }
    }
}
