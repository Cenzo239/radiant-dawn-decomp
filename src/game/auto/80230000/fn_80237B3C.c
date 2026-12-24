#include "game/auto/m2c_prelude.h"
#include "game/rI_801DD7D4/thp_read_bss.h"
M2C_UNK fn_8031FF98();
extern s32 lbl_804CBF70;

void fn_80237B3C(void) {
    if ((s32) lbl_804CBF70 != 0) {
        fn_8031FF98(lbl_80420A98);
        lbl_804CBF70 = 0;
    }
}
