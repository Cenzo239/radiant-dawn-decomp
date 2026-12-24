/* fn_8015F680 (0x178): exact (round m23). AI driver proc step: pick the next unit of the active side from the
 * config's unit list (PickUnit), or on an empty list restart the list for the second pass / finish the proc.
 * From equiv/fn_8015F680.cpp. Lever: the list walker as a named local declared first in PickUnit
 * (`Unit*** list = (Unit***)&lbl_804183F0.res[0x85];` before `Unit* u;`, walk `*(*list)++`); this gives the
 * hoisted config base r5 and the side byte r4 like the original. The pass counter in the switch is still read
 * through a volatile cast (original reload). */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_803CAB38[];
extern void fn_80045120(AiAct*, Unit*);
extern void fn_80083DC4(void*, int);
extern Unit* fn_80127CA0(Unit*);
extern void fn_80129160(void*);
extern void fn_80158C8C(void);
extern void fn_80163010(AiCfg*, Unit*);

static inline Unit* PickUnit(void) {
    Unit*** list = (Unit***)&lbl_804183F0.res[0x85];
    Unit* u;
    AiAct* act = &lbl_803CA870;
    u8 side = lbl_803CAB38[0x11];
    while ((u = *(*list)++) != NULL) {
        if (u->team[8] != side) continue;
        if (u->flags10C & 0x9D) continue;
        if (lbl_804183F0.res[0x86] > 0 && !(u->w3B4 & 0x10000)) continue;
        fn_80045120(act, u);
        fn_80163010(&lbl_804183F0, u);
        u->w3B4 &= ~0x18000;
        ((u8*)u)[0x3D0] = 0x40;
        u->b3BC = 0;
        lbl_804183F0.b1 = 0;
        memset(&lbl_804183F0.res[0], 0, 0x14);
        fn_80158C8C();
        lbl_804183F0.done = 0;
        *(Unit**)((u8*)u + 0x3C0) = fn_80127CA0(u);
        if (lbl_804183F0.res[0x86] == 0) {
            fn_80129160((u8*)u + 0x3C4);
        }
        break;
    }
    return u;
}

#pragma use_lmw_stmw off
void fn_8015F680(void* p) {
    if (PickUnit() == NULL) {
        switch (*(volatile int*)&lbl_804183F0.res[0x86]) {
        case 0:
            lbl_804183F0.res[0x85] = (int)&lbl_804183F0.res[5];
            lbl_804183F0.res[0x86]++;
            fn_80083DC4(p, 0);
            break;
        default:
            fn_80083DC4(p, 4);
            break;
        }
    }
}

}
