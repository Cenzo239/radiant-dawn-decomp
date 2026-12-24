/* Epilogue: the process script, its small callbacks and the virtual tables of the three kinds of drawers */
#include "game/rN_8025EEF0/epilogue.h"

#pragma use_lmw_stmw on

extern "C" {

void fn_802525A0(int a, f32 v);
void fn_800A1BC8(void* a, void* b);
int fn_800A1CB8(void* a);

void fn_8026FD38(EpilogueProc*, int v) {
    fn_802525A0(1, v);
}

void fn_8026FD78(EpilogueProc* p) { p->After(); }

void fn_8026FD88(EpilogueProc* p) { p->x40 ^= 1; }

BOOL fn_8026FD98(EpilogueProc* p) { return p->HasNext(); }

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80392648[66];
extern void* lbl_80392750[3];
extern void* lbl_8039275C[3];
extern void* lbl_80392768[3];
#else
/* The tables come behind the jump tables of fn_8026FE48 (0x803925AC..0x80392648). */
void fn_8026FE48(void* p);
void fn_80270348(void* p);
void fn_802713A0(u8* p);
int fn_802713E4(u8* p);
void fn_80271434(void* p);
void fn_8027163C(void* p);
void* fn_80271E4C(void* p, int del);
void* fn_80271E8C(u8* p, int del);
void fn_80271EF8(void* p);
void fn_802720BC(EpilogueProc* p);
void fn_802720CC(EpilogueProc* p);
void fn_80272138(EpilogueProc* p);
void fn_802721B8(EpilogueProc* p);
void fn_80272218(EpilogueProc* p, int v);
void fn_80272260(void* p);
void* fn_802723C4(void* p, int del);

/* The script; fn_80272404 starts the process. A command word has the opcode in bits 0-11, its length in words in bits
   12-15 and an argument in the high half: 0x1001 label, 0x100C go to a label, 0x1028 sleep (ms), 0x1104 wait for the
   fade, 0x2003 name, 0x2004 callback at the end, 0x2005 callback of every frame, 0x200F call, 0x2011 go to a label if the
   call returns 0, 0x2016 call with the argument, 0x201A call every frame until fn_80083B78, 0x2102 / 0x2103 fade in (2) or
   out (3) in the given time (ms). */
#pragma push
#pragma readonly_strings on
void* lbl_80392648[66] = {
    (void*)0x2003, (void*)"EpilogueProc", (void*)0x2004, (void*)fn_80272260, (void*)0x2016, (void*)fn_80272218,
    (void*)0x200F, (void*)fn_802721B8, (void*)0x201A, (void*)fn_80272138, (void*)0x200F, (void*)fn_802720CC,
    (void*)0x200F, (void*)fn_802720BC, (void*)0x2005, (void*)fn_80270348, (void*)0x22103, (void*)0x1F4,
    (void*)0x200F, (void*)fn_80271EF8, (void*)0x1104,
    /* label 0: the next character slides in; label 1: with a picture, it is shown before the text */
    (void*)0x1001, (void*)0x200F, (void*)fn_8027163C, (void*)0x201A, (void*)fn_80271434, (void*)0x1F41028,
    (void*)0x11001, (void*)0x22011, (void*)fn_802713E4, (void*)0x32103, (void*)0x3E8, (void*)0x1104, (void*)0x2005, 0,
    (void*)0x200F, (void*)fn_802713A0, (void*)0x2005, (void*)fn_80270348, (void*)0x22102, (void*)0x3E8, (void*)0x4E21028,
    /* label 2: the text; label 3: to the other side and on with the next one, or to the end */
    (void*)0x21001, (void*)0x201A, (void*)fn_8026FE48, (void*)0x3E81028,
    (void*)0x31001, (void*)0x42011, (void*)fn_8026FD98, (void*)0x200F, (void*)fn_8026FD88, (void*)0x100C,
    /* label 4: the end */
    (void*)0x41001, (void*)0x32103, (void*)0x1F4, (void*)0x1104, (void*)0x2005, 0, (void*)0x200F, (void*)fn_8026FD78,
    (void*)0x12102, 0, (void*)0x5DC2016, (void*)fn_8026FD38, (void*)0x5DC1028, 0,
};
#pragma pop

/* The virtual tables of the drawers that fn_80271EF8 and fn_8027163C create: two zero words (no RTTI), then the
   destructor. Weak like the tables of the original, whose code reaches each one by name. */
__declspec(weak) void* lbl_80392750[3] = {0, 0, (void*)fn_80271E8C}; /* the text */
__declspec(weak) void* lbl_8039275C[3] = {0, 0, (void*)fn_802723C4}; /* the frame of the text */
__declspec(weak) void* lbl_80392768[3] = {0, 0, (void*)fn_80271E4C}; /* the portrait */
#endif

struct UnitBox { u8 pad[0xEC]; void* mEC; u8 padF0[8]; UnitBox* mF8; void* mFC; };

void fn_802713A0(u8* p) {
    UnitBox* u = *(UnitBox**)(p + *(int*)(p + 0x40) * 4 + 0x60);
    void* a;
    if (u == 0) {
        return;
    }
    if (u->mF8 != 0) {
        a = u->mF8->mEC;
    } else {
        a = u->mFC;
    }
    if (a == 0) {
        return;
    }
    fn_800A1BC8(a, p);
}

int fn_802713E4(u8* p) {
    UnitBox* u = *(UnitBox**)(p + *(int*)(p + 0x40) * 4 + 0x60);
    void* a;
    if (u == 0) {
        return 0;
    }
    if (u->mF8 != 0) {
        a = u->mF8->mEC;
    } else {
        a = u->mFC;
    }
    if (a == 0) {
        return 0;
    }
    return fn_800A1CB8(a);
}

void* fn_80271E4C(void* p, int del) {
    if (p != 0) {
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void* fn_80271E8C(u8* p, int del) {
    if (p != 0) {
        if (p + 0x14 != 0 && *(u32*)(p + 0x14) >> 31) {
            fn_80079210(*(void**)(p + 0x1C));
        }
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void fn_802720BC(EpilogueProc* p) { p->Before(); }

void fn_802720CC(EpilogueProc* p) { p->Open(); }

void fn_80272138(EpilogueProc* p) { p->WaitForFiles(); }

void fn_802721B8(EpilogueProc* p) { p->Request(); }

void fn_80272218(EpilogueProc* p, int v) { p->PlayMusic(v); }

}
