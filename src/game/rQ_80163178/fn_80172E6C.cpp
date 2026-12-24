/* AI: the turn of an army in the mode of fn_801657A0, process "E_CP_Versus": instead of one unit after the other, the unit
 * of the whole army with the best action acts, and may move once more after it. Its scripts and its short steps; the steps
 * that choose the action are in the files of their names. The original file is 0x80172E6C..0x80175294. Names are guesses. */
#include "game/rQ_80163178/common.h"
#include "game/rQ_80163178/u_8016CB18.h"

extern "C" {

extern ListHdr lbl_803E7320[];
#if TARGET_PC
FE10_PROTO struct TileEntry * fn_800CFCB4(ListHdr*, int, int);
FE10_PROTO void fn_800CFC50(ListHdr*, int, int, u8, p32arg);
#else
int fn_800CFCB4(ListHdr*, int, int);            /* is there an entry of this tile? */
void fn_800CFC50(ListHdr*, int, int, u8, int);  /* add an entry: tile, unit, object */
#endif
void fn_80168BC0(void* parent); /* start the process that shows the action, "E_CP_Perform" */
void fn_80170F50(void);         /* set the AI flags of every unit */

/* the steps of the scripts, in this file and in the files of their names */
void fn_80172E6C(void);
u8 fn_80172E70(void);
u8 fn_80173188(void);
u8 fn_8017335C(void);
u8 fn_80173628(void);
u8 fn_801737FC(void);
u8 fn_80174014(void);
u8 fn_8017450C(void);
u32 fn_80174C2C(void);
u8 fn_80174CAC(void);
void fn_80174F90(void* parent);
void fn_80174FAC(void);
void fn_80174FC4(void);
int fn_80174FD4(void);
void fn_80175008(void);
int fn_80175018(void);
void fn_8017505C(Filt* f, Unit* v);

extern void* lbl_80387810[];
extern void* lbl_80387860[];
extern void* lbl_80387878[];
extern VisitorVt lbl_803878E0[1];

#if !TARGET_PC /* the port takes the data objects from the dtk split */

/* The scripts. In a command word bits 0-15 are the command and bits 16-31 its argument:
     0x2003 name                0x200F call
     0x1001 label               0x2010 goto if the function returns something else than 0
     0x100A wait one frame      0x2011 goto if it returns 0
                                0x2014 wait as long as it returns something else than 0 */
#pragma push
#pragma readonly_strings on

/* chooses the unit and its action (lbl_803CA870): the first step that finds one ends the process */
void* lbl_80387810[] = {
    (void*)0x2003, (void*)"E_CP_MainSeqVS",
    (void*)0x100A,
    (void*)0x00042010, (void*)fn_80172E70, /* attack, only one that the search marks with 2 in Unit::b3BC */
    (void*)0x00042010, (void*)fn_80173188, /* healing staff */
    (void*)0x00042010, (void*)fn_8017335C, /* healing item, its own or that of an ally */
    (void*)0x00042010, (void*)fn_80173628, /* any attack */
    (void*)0x00042010, (void*)fn_801737FC, /* staff of the other kind, 0x84 */
    (void*)0x00042010, (void*)fn_80174014, /* skill SID_GALLDRER, for a unit that has acted */
    (void*)0x00042010, (void*)fn_8017450C, /* move */
    (void*)0x00041001,
    0,
};

/* chooses the second move of the unit */
void* lbl_80387860[] = {
    (void*)0x2003, (void*)"E_CP_TwiceMoveSeqVS",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80174CAC,
    0,
};

/* the turn */
void* lbl_80387878[] = {
    (void*)0x2003, (void*)"E_CP_Versus",
    (void*)0x1001,
    (void*)0x200F, (void*)fn_80172E6C,
    (void*)0x00011001,
    (void*)0x200F, (void*)fn_80174FC4,     /* choose the action */
    (void*)0x2014, (void*)fn_80174FD4,
    (void*)0x00021001,
    (void*)0x200F, (void*)fn_80174F90,     /* show it */
    (void*)0x00032011, (void*)fn_80174C2C, /* may the unit move once more? */
    (void*)0x200F, (void*)fn_80175008,
    (void*)0x2014, (void*)fn_80175018,
    (void*)0x200F, (void*)fn_80174F90,
    (void*)0x00031001,
    (void*)0x200F, (void*)fn_80174FAC,
    (void*)0x00051001,
    0,
};

#pragma pop

/* fn_80174014: units of the own side that have acted */
VisitorVt lbl_803878E0[1] = {{0, 0, (VisitUnit)fn_8017505C, fn_8003CA1C}};

#endif

void fn_80172E6C(void) {
    fn_80170F50();
}

void fn_80174F90(void* parent) {
    if (lbl_804183F0.done) {
        fn_80168BC0(parent);
    }
}

/* the unit has acted */
void fn_80174FAC(void) {
    lbl_803CA870.unit->flags |= 1;
}

void fn_80174FC4(void) {
    fn_80081050(lbl_80387810, (void*)9);
}

int fn_80174FD4(void) {
    return fn_80083B84(lbl_80387810) != 0;
}

void fn_80175008(void) {
    fn_80081050(lbl_80387860, (void*)9);
}

int fn_80175018(void) {
    return fn_80083B84(lbl_80387860) != 0;
}

/* starts the turn; `parent` waits for it */
void fn_8017504C(void* parent) {
    fn_80081194(lbl_80387878, parent);
}

static inline BOOL SameSide(Unit* a, Unit* b) {
    return (u8)fn_8010E398(a->team, b->team) == 0;
}

/* lbl_803878E0::visitUnit */
void fn_8017505C(Filt* f, Unit* v) {
    if (SameSide(f->u, v) && (v->flags & 1) && !fn_800CFCB4(lbl_803E7320, v->x, (s8)*(u8*)&v->y)) {
        fn_800CFC50(lbl_803E7320, v->x, (s8)*(u8*)&v->y, v->tid, 0);
    }
}

}
