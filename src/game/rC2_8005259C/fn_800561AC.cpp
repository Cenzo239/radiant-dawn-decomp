#include "game/rC2_8005259C/decls.h"
#include "game/rC2_8005259C/u_80053E7C.h"
#pragma use_lmw_stmw on

extern "C" void fn_800561AC(void) {
    u8* b = fn_800CFB0C(fn_800CFD3C(&lbl_803E7320));
    fn_8002BCC4(&lbl_803C8E80);
    fn_80102928(b, -1, 0x10, 0, 0);
}

extern "C" void fn_80056208(void) {
    Unit* u = lbl_803CA870.unit;
    fn_800620A8(&lbl_803CAB38, u->x102, u->y103);
}

extern "C" void fn_80056278(void) {
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037E048[176];
#else
extern "C" {
void fn_80055DE8(void* proc);
void fn_80055F20(void* proc);
void fn_80055FB8(void);
}
#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the string pool */
#pragma readonly_strings on
/* E_WHOLECONDATK: a status condition for all units in reach (started by fn_8005627C) */
void* lbl_8037E048[44] = {
    (void*)0x2003, (void*)"E_WHOLECONDATK",
    (void*)0x200F, (void*)fn_80055DE8, /* makes the list, nearest first */
    (void*)0x100A,
    (void*)0x1001, /* 0: one target */
    (void*)0x200F, (void*)fn_80055F20,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80055FB8, /* rolls for the condition */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800561AC,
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
    (void*)0x200F, (void*)fn_80056208,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80056278,
    (void*)0x641001,
    0,
};
#pragma pop
#endif

extern "C" void fn_8005627C(void* parent) {
    fn_80081194(lbl_8037E048, parent);
}

#if !TARGET_PC
/* class table of the visitor of fn_800542D8 */
UnitVisitorVt lbl_8037E0F8 = {0, 0, fn_8005628C, fn_8003CA1C};
#endif

/* UnitVisitor::visitUnit: b is next to the visitor's unit, or its partner */
extern "C" void fn_8005628C(UnitVisitor* v, Unit2* b) {
    Unit2* a = v->u;
    if (b->f4->b8 == a->f4->b8 && b->pers->wdc) {
        if (fn_8012E944(b, a->pers) >= 0) {
            fn_8012E944(v->u, b->pers);
            if (v->u->f8 != b) {
                fn_8011996C(v->u, b, 1);
            } else {
                fn_8011996C(v->u, b, 2);
            }
        }
    }
}
