#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * fn_80083B84(void *);
#else
s32 fn_80083B84();
#endif
extern void *lbl_8038A8A8[]; /* process script of the unit info screen, defined in fn_801C6830.cpp */

s32 fn_801C6E78(void) {
    return fn_80083B84(lbl_8038A8A8) != 0;
}
