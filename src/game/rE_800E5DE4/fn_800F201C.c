/* fn_800F201C: exact (round 18). Colour by index from a 14-entry table (copied to the stack, as the original
   does). The table is the 56 bytes at lbl_80367A68 in .rodata, defined by the link unit of fn_800F22E8 (mapro_def.h):
   functions there address their constants from lbl_80367A58 on, so that object has to own the table. */
#include "game/rE_800E5DE4/types.h"
typedef struct ColorTable { GXColor c[14]; } ColorTable;
extern const ColorTable lbl_80367A68;
#pragma use_lmw_stmw on
u32 fn_800F201C(int i) {
    ColorTable t = lbl_80367A68;
    return *(u32*)&t.c[i];
}
