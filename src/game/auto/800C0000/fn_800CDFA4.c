#include "game/auto/m2c_prelude.h"
#include "game/rK_800CF8BC/procscript.h"
/* Static initialiser of the game sequence file (rK_800CF8BC/fn_800CD5F4.cpp): the flags, and the two words of its script
 * whose value was not a constant for the compiler. */
u32 OSGetResetCode();
#if TARGET_PC /* 32-bit words in the dtk split */
extern u8 lbl_803832E0[0x680];
#else
extern void* lbl_803832E0[0x1A0];
#endif
extern u32 lbl_804CB700;

void fn_800CDFA4(void) {
    lbl_804CB700 = 0;
    if (((OSGetResetCode() >> 0x1FU) != 0) && !(OSGetResetCode() & 0x10000)) {
        lbl_804CB700 |= 0x10000000;
    }
#if TARGET_PC
    M2C_FIELD(lbl_803832E0, s32 *, 0x43C) = 0x1E100A;
    M2C_FIELD(lbl_803832E0, s32 *, 0x490) = 0x1E100A;
#else
    lbl_803832E0[0x10F] = PS_SLEEP(30);
    lbl_803832E0[0x124] = PS_SLEEP(30);
#endif
}
