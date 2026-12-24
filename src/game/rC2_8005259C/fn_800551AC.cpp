#include "game/rC2_8005259C/more.h"
#include "game/rC2_8005259C/u_80053E7C.h"
#pragma use_lmw_stmw on

typedef struct ObjU30 {
    u8 pad0[0x30];
    Unit* u30;
} ObjU30;
extern "C" void fn_800551AC(ObjU30* p) {
    Unit* u = p->u30;
    fn_800620A8(&lbl_803CAB38, u->x102, u->y103);
}

typedef struct Obj30 {
    u8 pad0[0x30];
    void* p30;
    u8 pad34[0x3a - 0x34];
    u8 b3a;
} Obj30;
extern "C" void fn_80055218(Obj30* p) {
    fn_8006CCAC(&lbl_803C8E80, p->p30, p->b3a, p, 1);
}

extern "C" void fn_80055234(void) {
    lbl_803C8E80.f15ec |= 1;
    fn_8002BCC4(&lbl_803C8E80);
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037DE64[188];
#else
extern "C" {
struct Proc30;
void fn_80054EC4(struct Proc30* p);
void fn_80054F4C(E3x* e);
void fn_80055024(E55* e);
}
#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the string pool */
#pragma readonly_strings on
/* E_STONE: the shot of a map weapon (command 0x32), which hits the units on the list one after the other (started by
 * fn_8005524C) */
void* lbl_8037DE64[47] = {
    (void*)0x2003, (void*)"E_STONE",
    (void*)0x200F, (void*)fn_80054EC4, /* keeps the attacker's values in the process */
    (void*)0x100A,
    (void*)0x1001, /* 0: one target */
    (void*)0x200F, (void*)fn_80053E7C,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80054F4C, /* the damage */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80055024,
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
    (void*)0x200F, (void*)fn_800551AC,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80055218,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80055234,
    (void*)0x641001,
    0,
};
#pragma pop
#endif

extern "C" void fn_8005524C(void* parent) {
    fn_80081194(lbl_8037DE64, parent);
}
