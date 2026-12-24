#include "game/auto/m2c_prelude.h"
#include "game/rF_8017F400/event_vm.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036EA60) */
#if TARGET_PC
FE10_PROTO int fn_800C3C3C(char *, void *, unsigned char);
#else
M2C_UNK fn_800C3C3C();
#endif
extern u8 fn_801D0AE0[0x28];

#if !TARGET_PC /* the port takes the data objects from the dtk split */
VM lbl_8041EEB8; /* the machine with which fn_801D0A40 starts an event by its name */
#endif

/* Makes fn_801D0AE0 known to the event scripts. */
void fn_801D0B08(void) {
    fn_800C3C3C("TFXTstSignal", fn_801D0AE0, 0);
}
