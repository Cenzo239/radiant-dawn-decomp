/* fn_800F201C: colour by index from a table of 14 (copied to the stack, as the original does). First function of the
   map unit file (0x800F201C..0x800FC270); the table is defined in mapro_def.h. */
#include "game/rE_800E5DE4/types.h"
#include "game/rE_800E5DE4/mapro.h"
#pragma use_lmw_stmw on
u32 fn_800F201C(int i) {
    ColorTable t = lbl_80367A68;
    return *(u32*)&t.c[i];
}
