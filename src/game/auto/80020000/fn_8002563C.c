#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_8028392C(const void *, int, int, unsigned char, void *, int);
#else
M2C_UNK fn_8028392C();
#endif
extern const char lbl_80361260[]; /* the string pool, see fn_8002545C.c */

void fn_8002563C(s32 arg0) {
    fn_8028392C(lbl_80361260 + 0x32 /* "FM_ERR_ECC_CRIT_INTR" */, 0, 0, 1, arg0, 1);
}
