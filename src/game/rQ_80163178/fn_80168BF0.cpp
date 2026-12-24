/* AI: the process that shows the action the AI chose ("E_CP_Perform"): its script, its start and its first
   step, with the last step and the script of the cursor process ("E_CpPutCorsorProc") in front.
   fn_80168B54 has to stay ahead of fn_80168BF0: the compiler breaks one scheduling tie of fn_80168BF0
   (`li r0,1` against `addi r9,r9,lbl_803EC898@l`) the other way as long as no earlier function of the
   file contains an arithmetic or memory expression. */
#include "game/rQ_80163178/common.h"

class Pad5B8 {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual u32 v34();
};

extern "C" {

extern Pad5B8* lbl_804CB5B8;
extern u8 lbl_803CAB38[];
extern u8 lbl_804CB830;
void fn_80053A7C(void);
void fn_800620A8(u8*, f32, f32);
void fn_80133034(void);

static inline BOOL IsFog() { return lbl_804CB830 == 1 || lbl_804CB830 == 2; }

void fn_80168B54(u8* p) {
    if ((lbl_804CB5B8->v34() & 0x4400) != 0 || *(int*)(p + 0x64) > 0x2D) {
        fn_80083B78(p);
    } else {
        fn_80133034();
        *(int*)(p + 0x64) += 1;
    }
}

void fn_801689C8(f32* p);
void fn_80168A90(f32* p);
void fn_80168BF0(u8* p);
void fn_80168D88(void* p);
void fn_80169118(void* p);
void fn_80169254(void* p);
void fn_80169294(void* p);
void fn_801692E8(void* p);
void fn_8016935C(void);
void fn_80169500(void);
void fn_80280E68(void);
void fn_80280EA4(void);
int fn_8009F958(void* p); /* map events of the kinds 4, 7, 2 and 1 */
int fn_8009FB28(void* p);
int fn_8009F1A8(void* p);
int fn_8009EEEC(void* p);
int fn_800A1D40(void); /* game over */

extern void* lbl_80387438[12];
extern void* lbl_80387468[41];

/* The two scripts lie here in the original, in front of the jump table of fn_80169118. Low half of a word: opcode; high
 * half: its argument. 2003 name, 1001 label, 100A wait a frame (or for the child processes), 1206 wait for the camera,
 * 200F call, 2012 call and wait a frame if it returns 0, 201A call every frame, 2025 end the process of that name. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma readonly_strings on /* the names are .rodata (lbl_8036B108, lbl_8036B11C, lbl_8036B12C) */
/* the process that points the cursor at the target of the action; fn_80169118 starts it */
void* lbl_80387438[12] = {
    (void*)0x2003, (void*)"E_CpPutCorsorProc",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801689C8,
    (void*)0x200F, (void*)fn_80168A90, /* to label 99 when fog hides the tile */
    (void*)0x1206,
    (void*)0x201A, (void*)fn_80168B54,
    (void*)0x631001, /* 99 */
    0,
};

/* the process that shows the action; fn_80168BC0 starts it */
void* lbl_80387468[41] = {
    (void*)0x2003, (void*)"E_CP_Perform",
    (void*)0x200F, (void*)fn_80280E68,
    (void*)0x200F, (void*)fn_80168BF0, /* camera to the unit */
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80168D88, /* the unit moves */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80169118, /* cursor on the target */
    (void*)0x200F, (void*)fn_80280EA4,
    (void*)0x200F, (void*)fn_80169254, /* the action starts */
    (void*)0x100A,
    (void*)0x201A, (void*)fn_80169294, /* and ends */
    (void*)0x200F, (void*)fn_801692E8,
    (void*)0x200F, (void*)fn_8016935C,
    (void*)0x200F, (void*)fn_80169500,
    (void*)0x200F, (void*)fn_80280E68,
    (void*)0x2025, (void*)"E_TaikiToken",
    (void*)0x2012, (void*)fn_8009F958,
    (void*)0x2012, (void*)fn_8009FB28,
    (void*)0x2012, (void*)fn_8009F1A8,
    (void*)0x2012, (void*)fn_8009EEEC,
    (void*)0x2012, (void*)fn_800A1D40,
    (void*)0x100A,
    0,
};
#pragma pop
#endif

void fn_80168BC0(void* parent) {
    fn_80081194(lbl_80387468, parent);
    fn_80053A7C();
}

/* Shows the action of the AI unit unless fog hides both its old and its new tile; p[0x34] tells
   whether it is shown. Action 0x26 moves the camera in either case. */
void fn_80168BF0(u8* p) {
    AiAct* a = &lbl_803CA870;
    Map* m = &lbl_803EC898;
    p[0x34] = 1;
    if (IsFog() && lbl_803CAB38[0x11] == 1) {
        if (m->ter[2][a->x0 + a->y0 * 0x40] != 0 || m->ter[2][a->x + a->y * 0x40] != 0) {
            fn_800620A8(lbl_803CAB38, a->x0, a->y0);
        } else {
            p[0x34] = 0;
            if (a->action == 0x26) {
                fn_800620A8(lbl_803CAB38, a->x0, a->y0);
            }
        }
    } else {
        fn_800620A8(lbl_803CAB38, a->x0, a->y0);
    }
}

}
