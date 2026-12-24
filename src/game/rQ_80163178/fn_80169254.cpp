/* AI: the last steps of the process "E_CP_Perform" (its script is lbl_80387468 in fn_80168BF0.cpp): start the action
 * that the AI chose, wait for its end and clean up. Names are guesses. */
#include "game/rQ_80163178/common.h"

struct PerformProc : Proc {
    BOOL (*isOver)(Proc*); /* 0x30: set by the actions that take time */
    u8 shown;              /* 0x34: fn_80168BF0 */
};

extern "C" {

int fn_8004564C(AiAct* a, void* proc); /* start the action */
void fn_800466B4(AiAct* a, void* proc);
void fn_8004559C(AiAct* a, int);
void fn_80171188(Unit* u);

void fn_80169254(PerformProc* p) {
    AiAct* a = &lbl_803CA870;
    p->isOver = 0;
    switch (a->action) {
    case 0:
    case 1:
    case 0x24:
        break;
    default:
        fn_8004564C(a, p);
    }
}

/* every frame, until the action is over */
void fn_80169294(PerformProc* p) {
    u32 r;
    if (p->isOver != 0) {
        r = p->isOver(p);
    } else {
        r = 1;
    }
    if (r == 1) {
        fn_80083B78(p);
    }
}

void fn_801692E8(PerformProc* p) {
    fn_800466B4(&lbl_803CA870, p);
    if (lbl_803CA870.unit != 0 && lbl_803CA870.unit->person != 0) {
        fn_80171188(lbl_803CA870.unit);
    }
    if (lbl_803CA870.unit2 != 0 && lbl_803CA870.unit2->person != 0) {
        fn_80171188(lbl_803CA870.unit2);
    }
}

void fn_80169500(void) {
    fn_8004559C(&lbl_803CA870, 1);
}

}
