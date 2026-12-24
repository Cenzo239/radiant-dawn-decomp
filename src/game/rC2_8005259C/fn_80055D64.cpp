#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void fn_80055D64(void) {
    Unit* u = lbl_803CA870.unit;
    fn_800620A8(&lbl_803CAB38, u->x102, u->y103);
}

extern "C" void fn_80055DD4(void) {
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* lbl_80361CB0: class name of lbl_8037DF90, the process fn_80055DD8 starts; the TU's .rodata has it between
 * the battle records of fn_80055A64 and those of fn_80055FB8. */
extern "C" {
extern const char lbl_80361CB0[] = "E_WHOLEATK";
}
#endif

extern "C" void fn_80055DD8(void* parent) {
    fn_80081194(lbl_8037DF90, parent);
}
