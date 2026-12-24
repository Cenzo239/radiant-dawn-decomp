/* Conversation room: the two process scripts, their small callbacks and the creation of the processes; accessors */
#include "game/rN_8025EEF0/room.h"

#pragma use_lmw_stmw on

extern "C" {

void fn_80272ED0(void* p);
void fn_80068C58(void);
void fn_80044850(void);
void fn_800F3874(void);
void fn_800763E0(const char* s);

/* conversation list: current slot's entry */
void fn_8027CC3C(void) {
    lbl_804CC06C->m0 |= 1;
    fn_80272ED0(lbl_804CC06C->items[curS()]);
}

void fn_8027CD44(void) {
    lbl_804CC06C->m0 &= ~1;
    if (((ConvItem*)lbl_804CC06C->items[curS()])->m8 == 0) {
        fn_80068C58();
    }
    fn_80044850();
    fn_800F3874();
}

/* The scroll bar; its class table is lbl_80392578 (fn_8026F630.cpp). */
struct Pad28 { u8 pad[0x28]; };
class DtorObj : public Pad28 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void dtor(int del);
};

void fn_8027D46C(void) {
    DtorObj* o = (DtorObj*)roomData()->m58;
    if (o != 0) {
        o->dtor(1);
    }
    if (lbl_804CC06C->m4 != 0) {
        fn_800761F0(lbl_804CC06C->m4);
        lbl_804CC06C->m4 = 0;
    }
    fn_80006A2C(&lbl_804CC06C->room.m5C);
    fn_80078E24(lbl_804CC068->m30);
    lbl_804CC068->m30 = 0;
}

void fn_8027D548(void) {
    fn_800763E0("Mess/e_yell_fe8.m");
    DtorObj* o = (DtorObj*)roomData()->m58;
    if (o != 0) {
        o->dtor(1);
    }
    fn_80006A2C(&lbl_804CC074->room.m5C);
    fn_80078E24(lbl_804CC070->m30);
    lbl_804CC070->m30 = 0;
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80392840[46];
extern void* lbl_803928F8[23];
#else
void fn_8027ACDC(void);
void fn_8027AF54(void);
void fn_8027BC1C(void);
void fn_8027C1B4(void);
void fn_8027C5CC(void);
void fn_8027CE60(void);
void fn_8027D14C(void);

/* The scripts of the two processes. A command word has the opcode in bits 0-11, its length in words in bits 12-15 and an
   argument in the high half: 0x1001 label, 0x100A wait a frame, 0x100C go to a label, 0x1104 wait for the fade, 0x1106
   close the last heap, 0x110F wait for the callbacks that run after drawing, 0x2003 name, 0x2004 callback at the end,
   0x2005 callback of every frame, 0x200F call, 0x201A call every frame until fn_80083B78 or a jump (fn_80083DC4),
   0x2102 fade in (2) or out (3) in the given time (ms), 0 end. */
#pragma push
#pragma pool_strings off /* the names stand one by one in front of the string pool (0x80373570, 0x80373584) */
void* lbl_80392840[46] = {
    (void*)0x2003, (void*)"E_ConversationRoom", (void*)0x2004, (void*)fn_8027D46C, (void*)0x100A,
    (void*)0x32102, (void*)0x64, (void*)0x1104, (void*)0x200F, (void*)fn_8027CE60, (void*)0x2005, (void*)fn_8027ACDC,
    (void*)0x22102, (void*)0xFA,
    /* label 0: the lists of the chapters and the characters; label 1: the conversations of one of them */
    (void*)0x1001, (void*)0x201A, (void*)fn_8027BC1C,
    (void*)0x11001, (void*)0x201A, (void*)fn_8027C1B4,
    /* label 2: a conversation was chosen */
    (void*)0x21001, (void*)0x32102, (void*)0xFA, (void*)0x1104, (void*)0x200F, (void*)fn_8027CC3C,
    (void*)0x200F, (void*)fn_8027CD44, (void*)0x12102, 0, (void*)0x100A, (void*)0x110F, (void*)0x1106,
    (void*)0x100A, (void*)0x110F, (void*)0x1106, (void*)0x22102, (void*)0xFA, (void*)0x1104, (void*)0x1100C,
    /* label 3: the end */
    (void*)0x31001, (void*)0x1104, (void*)0x32102, (void*)0xFA, (void*)0x1104, 0,
};
void* lbl_803928F8[23] = {
    (void*)0x2003, (void*)"E_ConversationRoomFe8", (void*)0x2004, (void*)fn_8027D548, (void*)0x100A,
    (void*)0x32102, (void*)0x64, (void*)0x1104, (void*)0x200F, (void*)fn_8027D14C, (void*)0x2005, (void*)fn_8027AF54,
    (void*)0x22102, (void*)0xFA,
    /* label 4: the list; label 5: the end */
    (void*)0x41001, (void*)0x201A, (void*)fn_8027C5CC,
    (void*)0x51001, (void*)0x1104, (void*)0x32102, (void*)0xFA, (void*)0x1104, 0,
};
#pragma pop
#endif

void fn_8027D60C(void* parent) {
    lbl_804CC068 = (ConvProc*)fn_80081194(lbl_80392840, parent);
    lbl_804CC068->m30 = (ConvSt*)fn_80078CCC(0x1F0, "", 0);
    lbl_804CC06C = lbl_804CC068->m30;
}

void fn_8027D668(void* parent) {
    lbl_804CC070 = (Fe8Proc*)fn_80081194(lbl_803928F8, parent);
    lbl_804CC070->m30 = (Fe8St*)fn_80078CCC(0xF4, "", 0);
    lbl_804CC074 = lbl_804CC070->m30;
}

BOOL fn_8027D6C4(void) { return isRoom(); }

int fn_8027D6F8(ConvItem* p) { return p->mC; }
int fn_8027D700(Fe8Item* p) { return p->k20; }
int fn_8027D708(Fe8Item* p) { return p->k28; }
int fn_8027D710(Fe8Item* p) { return p->fC; }
int fn_8027D718(Fe8Item* p) { return p->f8; }
int fn_8027D720(Fe8Item* p) { return p->f14; }
int fn_8027D728(Fe8Item* p) { return p->k24; }
int fn_8027D730(Fe8Item* p) { return p->f10; }
int fn_8027D738(Fe8Item* p) { return p->f1C; }
int fn_8027D740(Fe8Item* p) { return p->f18; }

f64 fn_80295CF0(f64 v);
f64 fn_8027D748(int v) { return fn_80295CF0(v); }

}
