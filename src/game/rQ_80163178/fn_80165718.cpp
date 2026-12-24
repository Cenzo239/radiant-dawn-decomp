/* AI: the process of an AI phase, "E_CP_PhaseMain". This is one whole original file, 0x80165718..0x801658E4: it loads the
 * AI data file, starts the process in one of three modes, and sets up and clears the AI state around the phase.
 * Names are guesses. */
#include "game/rQ_80163178/types.h"
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036B0D0) */

extern "C" {

void fn_8023F1A0(const char* path, int flags);         /* start loading a file */
void* fn_80075FB4(const char* path, int flags);        /* get a loaded file */
void* fn_80078CCC(u32 size, const char* name, int a);  /* allocate */
void fn_80078E24(void* p);                             /* free */
void* memset(void*, int, u32);
int fn_801148D8(Map* m, int grid); /* size of a grid of the map */
void fn_8015F65C(void* proc);      /* start the process of the units' turns */
void fn_8017504C(void* proc);      /* the same for the third mode */
void fn_80161BA4(void);
void fn_80164CD0(void); /* look up the items of lbl_80387380 */
void fn_80169510(void); /* look up the items of lbl_80387690 */
void fn_80170F50(void); /* set the AI flags of every unit */

void fn_80165820(void);
void fn_8016589C(void* proc);
void fn_801658A0(void* proc);
void fn_801658A4(void);

extern void* lbl_804CB8C0; /* the AI data file, cp/cp_data.cms */
extern u16* lbl_804CB8C4;  /* saved copy of a path grid of the map, for the length of the phase */
extern void* lbl_803873C8[];
extern void* lbl_803873F0[];

#if !TARGET_PC /* the port takes the data objects from the dtk split */

void* lbl_804CB8C0;
u16* lbl_804CB8C4;

#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the functions' pool */
/* script of the process; the event code finds the process by this table when it ends the phase (fn_8009A030) */
void* lbl_803873C8[] = {
    (void*)0x2003, (void*)"E_CP_PhaseMain", /* name */
    (void*)0x100A,                          /* wait one frame */
    (void*)0x200F, (void*)fn_80165820,      /* call */
    (void*)0x200F, (void*)fn_8016589C,      /* call */
    (void*)0x200F, (void*)fn_801658A4,      /* call */
    0,
};

/* script of the process in the mode of fn_801657A0 */
void* lbl_803873F0[] = {
    (void*)0x2003, (void*)"E_CP_PhaseMain", /* name */
    (void*)0x100A,                          /* wait one frame */
    (void*)0x200F, (void*)fn_80165820,      /* call */
    (void*)0x200F, (void*)fn_801658A0,      /* call */
    (void*)0x200F, (void*)fn_801658A4,      /* call */
    0,
};
#pragma pop

#endif

void fn_80165718(void) {
    fn_8023F1A0("cp/cp_data.cms", 0xC20);
}

void fn_80165728(void) {
    lbl_804CB8C0 = fn_80075FB4("cp/cp_data.cms", 0x20);
    fn_80169510();
    fn_80164CD0();
    fn_80161BA4();
}

/* the three modes of an AI phase: AiCfg::flags */
void fn_80165764(void* parent) {
    fn_80081194(lbl_803873C8, parent);
    lbl_804183F0.flags = 1;
}

void fn_801657A0(void* parent) {
    fn_80081194(lbl_803873F0, parent);
    lbl_804183F0.flags = 0x10;
}

void fn_801657DC(void* parent) {
    fn_80081194(lbl_803873C8, parent);
    lbl_804183F0.flags = 8;
}

u16* fn_80165818(void) {
    return lbl_804CB8C4;
}

/* first step of the process */
void fn_80165820(void) {
    lbl_804183F0.op = 0xFFFF;
    *(u8*)&lbl_804183F0.padC = 2;
    fn_80170F50();
    memset(lbl_804183F0.res, 0, sizeof(lbl_804183F0.res));
    lbl_804CB8C4 = (u16*)fn_80078CCC(fn_801148D8(&lbl_803EC898, 6), "", 0);
}

/* second step */
void fn_8016589C(void* proc) {
    fn_8015F65C(proc);
}

void fn_801658A0(void* proc) {
    fn_8017504C(proc);
}

/* last step */
void fn_801658A4(void) {
    lbl_804183F0.flags = 0;
    fn_80078E24(lbl_804CB8C4);
    lbl_804CB8C4 = 0;
}

}
