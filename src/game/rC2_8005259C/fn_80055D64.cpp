#include "game/rC2_8005259C/decls.h"
#include "game/rC2_8005259C/u_80053E7C.h"
#pragma use_lmw_stmw on

extern "C" void fn_80055D64(void) {
    Unit* u = lbl_803CA870.unit;
    fn_800620A8(&lbl_803CAB38, u->x102, u->y103);
}

extern "C" void fn_80055DD4(void) {
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037DF90[184];
#else
extern "C" {
void fn_8005586C(void* proc);
void fn_800559CC(void* proc);
void fn_80055A64(void* proc);
void fn_80055C30(void);
}
#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the string pool */
#pragma readonly_strings on
/* E_WHOLEATK: an attack on all units in reach (started by fn_80055DD8) */
void* lbl_8037DF90[46] = {
    (void*)0x2003, (void*)"E_WHOLEATK",
    (void*)0x200F, (void*)fn_8005586C, /* makes the list, nearest first */
    (void*)0x100A,
    (void*)0x1001, /* 0: one target */
    (void*)0x200F, (void*)fn_800559CC,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80055A64, /* the damage */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80055C30,
    (void*)0x2012, (void*)fn_80053DBC,
    (void*)0x200F, (void*)fn_80054B7C,
    (void*)0x200F, (void*)fn_80113370,
    (void*)0x2025, (void*)"E_TaikiToken",
    (void*)0x2012, (void*)fn_8009FB28,
    (void*)0x2012, (void*)fn_8009F1A8,
    (void*)0x2012, (void*)fn_8009EEEC,
    (void*)0x2012, (void*)fn_800A1D40,
    (void*)0x200F, (void*)fn_80053A7C,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80053F34,
    (void*)0x100C,
    (void*)0x631001, /* back to the attacker */
    (void*)0x200F, (void*)fn_80113370,
    (void*)0x200F, (void*)fn_80055D64,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80055DD4,
    (void*)0x641001,
    0,
};
#pragma pop
#endif

extern "C" void fn_80055DD8(void* parent) {
    fn_80081194(lbl_8037DF90, parent);
}
