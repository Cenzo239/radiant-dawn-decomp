#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_801D5DC4.h"
#if TARGET_PC
FE10_PROTO void fn_80006A64(void *, void *, unsigned int);
#else
/* prototypes (the original calls set no cr6: compiled as C++, `f()` would become `f(...)`) */
void fn_80006A64(void *, void *, int);
#endif

void fn_801DAEDC(s32 arg0, s8 arg1) {
    fn_80006A64(lbl_804CBDFC, (void *) arg0, arg1 + 1);
}
