/* AI: the decision process, 8015F65C..80160508: its process scripts, most of their callbacks and the ways to decide an
 * action (lbl_80386F7C). */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

/* The process "E_CP_Decide". */
struct DrvProc : Proc {
    u8 pad[4];
    int next;  /* 0x34: label its script goes on at, 1 no action or 2 an action to run */
};

/* One way to decide the action of a unit; nonzero once an action is set (AiCfg::done). */
typedef int (*AiStep)(Unit*);

extern "C" {

extern void fn_80083DC4(void*, int);
extern void fn_80168BC0(void*);
extern void fn_800A20F4(void);
extern void fn_8004559C(AiAct*, int);
extern void fn_80166720(Unit*);
extern u32 fn_80159008(Unit*);
extern u8 fn_80158CA0(Unit*);
extern u32 fn_80159124(Unit*);
extern u8 fn_80158DB8(Unit*);
extern void fn_80164D18(Unit*);
extern void fn_80127A8C(Unit*);
extern int fn_80163178(Unit*);
extern int fn_80106E30(void*);
extern int fn_80152C18(Unit*);
extern int fn_80152274(Unit*);
extern int fn_8015246C(Unit*);
extern int fn_80152604(Unit*);
extern void fn_801529DC(Unit*);
extern int fn_80152A34(Unit*);
extern int fn_80152AC8(Unit*);
extern int fn_80152940(Unit*);
extern int fn_8016D0B0(Unit*);

int fn_8015FDA4(Unit* u);
int fn_80160018(Unit* u);
int fn_8016012C(Unit* u);
int fn_801602E8(Unit* u);
int fn_80160370(Unit* u);
int fn_801603F8(Unit* u);
int fn_80160440(Unit* u);

void fn_8015F66C(void);
void fn_8015F680(void* p);
void fn_8015F7F8(void);
BOOL fn_8015F808(void);
void fn_8015F83C(void);
BOOL fn_8015F84C(void);
void fn_8015F880(void);
BOOL fn_8015F890(void);
void fn_8015F8C4(DrvProc* p);
void fn_8015F8D0(void* p);
void fn_8015F8EC(void* p);
void fn_8015F914(void* p);
u32 fn_8015F9E8(void);
void fn_8015FAF8(void);
void fn_8015FB10(void);
void fn_8015FB1C(void);
void fn_8015FB20(void);
void fn_8015FCAC(void);
void fn_80167E08(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern AiStep* lbl_80386F7C[];
extern u8 lbl_80386F88[];
extern u8 lbl_80387020[];
extern u8 lbl_80387038[];
extern u8 lbl_80387060[];
#else
/* The ways to decide, tried one after the other (AiCfg::b1) until one sets an action. The second list is for the units
 * of the player's side that the computer moves (fn_8016D0B0), the first for all others (AiCfg::b0). */
AiStep lbl_80386F60[] = {fn_8015FDA4, fn_80160018, fn_8016012C, fn_801602E8, fn_80160370, fn_801603F8, NULL};
AiStep lbl_804CA7A8[] = {fn_80160440, NULL};
AiStep* lbl_80386F7C[] = {lbl_80386F60, lbl_804CA7A8, NULL};

/* Process scripts. A word is a command and, in its upper half, a number: 0x2003 name of the process, 0x200F call,
 * 0x2014 wait as long as the callback returns nonzero, 0x100A wait one frame, 0x1001 label n, 0x100C go to label n,
 * 0x2011 go to label n if the callback returns 0; the 0x2xxx commands take a second word. 0 ends the script. */
#pragma push
#pragma readonly_strings on
/* The turn of one side: its units decide and act one after the other. */
void* lbl_80386F88[] = {
    (void*)0x2003, (void*)"E_CP_Decide",
    (void*)0x200F, (void*)fn_8015F66C,
    (void*)0x1001,                       /* 0: a pass over the units, in the order fn_80167E08 gives them */
    (void*)0x200F, (void*)fn_8015F7F8,
    (void*)0x2014, (void*)fn_8015F808,
    (void*)0x11001,                      /* 1: the next unit decides (at the end of the list go to 0 or 4) */
    (void*)0x200F, (void*)fn_8015F680,
    (void*)0x200F, (void*)fn_8015F83C,
    (void*)0x2014, (void*)fn_8015F84C,
    (void*)0x200F, (void*)fn_8015F8C4,
    (void*)0x21001,                      /* 2: it acts, and decides again if it may act twice */
    (void*)0x200F, (void*)fn_8015F8D0,
    (void*)0x200F, (void*)fn_8015F914,
    (void*)0x32011, (void*)fn_8015F9E8,
    (void*)0x200F, (void*)fn_8015F880,
    (void*)0x2014, (void*)fn_8015F890,
    (void*)0x200F, (void*)fn_8015F8EC,
    (void*)0x31001,                      /* 3: the unit is done */
    (void*)0x200F, (void*)fn_8015FAF8,
    (void*)0x1100C,
    (void*)0x41001,                      /* 4: all units are done */
    0,
};
/* Its child processes: the order of the units, the action of a unit and its second action. */
void* lbl_80387020[] = {(void*)0x2003, (void*)"E_CP_SetupOrder", (void*)0x100A, (void*)0x200F, (void*)fn_80167E08, 0};
void* lbl_80387038[] = {(void*)0x2003, (void*)"E_CP_MainSequence", (void*)0x100A, (void*)0x200F, (void*)fn_8015FB10,
                        (void*)0x200F, (void*)fn_8015FB1C, (void*)0x200F, (void*)fn_8015FB20, 0};
void* lbl_80387060[] = {(void*)0x2003, (void*)"E_CP_TwiceMoveSequence", (void*)0x100A, (void*)0x200F,
                        (void*)fn_8015FB10, (void*)0x200F, (void*)fn_8015FB1C, (void*)0x200F, (void*)fn_8015FCAC, 0};
#pragma pop
#endif

#pragma use_lmw_stmw off
void fn_8015F65C(void* p) { fn_80081194(lbl_80386F88, p); }

#pragma use_lmw_stmw off
void fn_8015F7F8(void) { fn_80081050(lbl_80387020, (void*)9); }
#pragma use_lmw_stmw off
BOOL fn_8015F808(void) { return fn_80083B84(lbl_80387020) != NULL; }
#pragma use_lmw_stmw off
void fn_8015F83C(void) { fn_80081050(lbl_80387038, (void*)9); }
#pragma use_lmw_stmw off
BOOL fn_8015F84C(void) { return fn_80083B84(lbl_80387038) != NULL; }
#pragma use_lmw_stmw off
void fn_8015F880(void) { fn_80081050(lbl_80387060, (void*)9); }
#pragma use_lmw_stmw off
BOOL fn_8015F890(void) { return fn_80083B84(lbl_80387060) != NULL; }

#pragma use_lmw_stmw off
void fn_8015F8C4(DrvProc* p) { fn_80083DC4(p, (u8)p->next); }

#pragma use_lmw_stmw off
void fn_8015F8D0(void* p) {
    if (lbl_804183F0.done != 0) {
        fn_80168BC0(p);
    }
}

#pragma use_lmw_stmw off
void fn_8015F8EC(void* p) {
    if (lbl_804183F0.done != 0) {
        fn_80168BC0(p);
    } else {
        fn_8004559C(&lbl_803CA870, 0);
    }
}

#pragma use_lmw_stmw off
void fn_8015FB10(void) { fn_80166720(lbl_803CA870.unit); }
#pragma use_lmw_stmw off
void fn_8015FB1C(void) { fn_800A20F4(); }

#pragma use_lmw_stmw off
int fn_801602E8(Unit* u) {
    int i;
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    i = 0;
    for (;;) {
        if (fn_80159008(u) == 1) {
            break;
        }
        if (i > 0xFF) {
            fn_80158CA0(u);
            break;
        }
        i++;
    }
    return lbl_804183F0.done;
}

#pragma use_lmw_stmw off
int fn_80160370(Unit* u) {
    int i;
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    i = 0;
    for (;;) {
        if (fn_80159124(u) == 1) {
            break;
        }
        if (i > 0xFF) {
            fn_80158DB8(u);
            break;
        }
        i++;
    }
    return lbl_804183F0.done;
}

#pragma use_lmw_stmw off
int fn_801603F8(Unit* u) {
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    fn_80164D18(u);
    return lbl_804183F0.done;
}

#pragma use_lmw_stmw off
int fn_80160440(Unit* u) {
    fn_80127A8C(u);
    fn_80163178(u);
    switch ((u8)fn_80106E30(u->ai)) {
    case 1:
        fn_80152274(u);
        break;
    case 2:
        fn_8015246C(u);
        break;
    case 3:
        fn_80152604(u);
        break;
    case 4:
        fn_801529DC(u);
        break;
    case 5:
        fn_80152A34(u);
        break;
    case 6:
        fn_80152AC8(u);
        break;
    case 7:
        fn_80152940(u);
        break;
    case 0:
        fn_80152C18(u);
        break;
    }
    return lbl_804183F0.done;
}

#pragma use_lmw_stmw off
void fn_8015F66C(void) { *(int*)((u8*)&lbl_804183F0 + 0x228) = 0; }

extern void fn_80164BA8(Unit*);
extern int fn_8016335C(Unit*);
extern int fn_801635B8(Unit*, int);
extern int fn_80163808(Unit*, u16);
extern int fn_80163C8C(Unit*, u16);
extern int fn_80164064(Unit*, u16);
extern int fn_80164330(Unit*, u16);
extern int fn_80163AF0(Unit*, u16);
extern void fn_80164A78(Unit*);

#pragma use_lmw_stmw off
int fn_8016012C(Unit* u) {
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    if (fn_8016335C(u) && fn_80163178(u)) {
        if (fn_801635B8(u, 0)) {
            return lbl_804183F0.done;
        }
        if (fn_80163808(u, 0xFFFF)) {
            return lbl_804183F0.done;
        }
        if (u->w3B4 & 8) {
            if (fn_80163AF0(u, 0xFFFF)) {
                if (lbl_803CA870.action == 1) {
                    fn_80164A78(u);
                }
                return lbl_804183F0.done;
            }
        } else if (fn_80163C8C(u, 0xFFFF)) {
            fn_80164BA8(u);
        } else if (fn_80164064(u, 0xFFFF)) {
            fn_80164BA8(u);
        } else if (fn_80164330(u, 0xFFFF)) {
            fn_80164BA8(u);
        }
    } else if ((u->w3B4 & 8) && fn_80163AF0(u, 0xFFFF) && lbl_803CA870.action == 1) {
        fn_80164A78(u);
    }
    return lbl_804183F0.done;
}

extern u8 lbl_803CAB38[];
extern u32 fn_80045274(AiAct*);
extern void fn_80045548(AiAct*);

#pragma use_lmw_stmw off
u32 fn_8015F9E8(void) {
    AiAct* act = &lbl_803CA870;
    Unit* u = act->unit;
    if (u->hp == 0 || (u->flags10C & 0x18)) {
        return 0;
    }
    fn_80163178(u);
    if ((u->w3B4 & 1) && fn_8016335C(u) != 0 && lbl_80386F7C[lbl_804183F0.b0][lbl_804183F0.b1] == fn_8016012C) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    if (lbl_803CAB38[0x11] != u->team[8]) {
        return 0;
    }
    return fn_80045274(act);
}

#pragma use_lmw_stmw on
void fn_8015FB20(void) {
    AiAct* act = &lbl_803CA870;
    Unit* u = act->unit;
    if (fn_8016D0B0(u) != 0) {
        lbl_804183F0.b0 = 1;
    } else {
        lbl_804183F0.b0 = 0;
    }
    while (lbl_80386F7C[lbl_804183F0.b0][lbl_804183F0.b1] != NULL) {
        lbl_804183F0.op = 0xFFFF;
        u->b3BC = 0;
        if (lbl_80386F7C[lbl_804183F0.b0][lbl_804183F0.b1](u) != 0) {
            break;
        }
        lbl_804183F0.b1++;
    }
    if (lbl_804183F0.done == 0 || (u->w3B4 & 0x400000) ||
        (act->action == 1 && act->x == u->x && act->y == u->y)) {
        if (!(u->w3B4 & 0x8000)) {
            u->w3B4 |= 0x10000;
        }
        u->w3B4 &= ~0x400000;
        fn_80045548(act);
        ((DrvProc*)fn_80083B84(lbl_80386F88))->next = 1;
    } else {
        ((DrvProc*)fn_80083B84(lbl_80386F88))->next = 2;
    }
}
}
