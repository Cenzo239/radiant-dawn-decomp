/* fn_8006D19C: exact (round m35). Lever (m34 cast-copy rule): all three parameters are copied into own locals, the two pointers through `(T*)(void*)` casts, declared gain, u, log = r31, r30, r29; plain copies are coalesced back and the parameters are then coloured in reverse parameter order. Adds experience and handles the level-up gauge. */
/* Battle: experience, 8006C2D0..8006DE18. */
#include "game/rO_80065D64/trap.h"
#pragma auto_inline off

struct BU {
    Unit u;              /* 0 */
    Unit* real;          /* 3F0 */
    u8 pad3F4[0x47F - 0x3F4];
    u8 gain;             /* 47F */
    u8 pad480[0x484 - 0x480];
    u8 b484;             /* 484 */
    u8 pad485[0x492 - 0x485];
    u8 b492;             /* 492 */
    u8 b493[0x4A0 - 0x493]; /* 493 */
};

struct Battle {
    BU a;                /* 0 */
    BU b;                /* 4A0 */
    u8 pad940[0xDE0 - 0x940];
    u8 log[0x15EC - 0xDE0]; /* DE0 */
    u32 flags;           /* 15EC */
};

struct Mode2 { u32 pad : 30; u32 kind : 2; };

struct VB0 { u32 a; };
class VThing : public VB0 {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual int v50();
    virtual int v54();
};

extern "C" {
extern u8 lbl_803CAB38[];
extern f32 lbl_804CD008;
extern u32 lbl_803CB860[];
extern u8 lbl_8037FA70[];
extern u8 fn_8010E398(u8*, u8*);
extern Mode2* fn_80060728(void*);
extern u8 fn_801204E8(BU*);
extern int fn_8011B77C(void*, void*);
extern void* lbl_804CA4FC;
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
extern int fn_80126B0C(BU*);
extern void fn_8002600C(void*, int, int);
extern void fn_8006D19C(BU*, int, u8*);
extern void fn_80062A7C(void*, u8);
extern void fn_80062A8C(void*, u8);
extern u8 fn_801207B4(BU*, u8);
extern u8 fn_8006CA04(BU*, BU*);
extern u8 fn_8006CB24(BU*, BU*);
extern u16** fn_80030CF4(BU*);
extern s16 fn_8010EA40(void);
extern s16 fn_8010ED38(void);
extern s16 fn_8010EB70(void);
extern s16 fn_8010E9AC(void);
extern s16 fn_8010EAD8(void);
extern u8 fn_80126BA4(BU*);
extern u8 fn_80126C28(BU*);
extern u8 fn_80126D28(BU*);
extern void fn_80126B80(Unit*, u8);
extern void fn_801282F0(Unit*, u8*);
extern void fn_80026CD8(Battle*, BU*, int);
extern void fn_80194524(void*);

extern Battle lbl_803C8E80;
void fn_8006DCF0(BU* u, u8* log);

void fn_8006D19C(BU* u0, int gain0, u8* log0) {
    int gain = gain0;
    BU* u = (BU*)(void*)u0;
    u8* log = (u8*)(void*)log0;
    if (gain != 0) {
        gain += fn_80126B0C(u);
        lbl_803C8E80.flags |= 0x400;
        if ((u8)gain >= 100) {
            Job* j = u->u.job;
            gain = (u8)(gain - 100);
            u8 v = 0xFF;
            u8 q = ((u8*)j)[0xFA];
            if (q != 0) {
                v = q;
            }
            if (v != 0 && (s8)u->u.ugauge + 1 >= v) {
                u->u.flags10C |= 0x40000;
                lbl_803C8E80.flags |= 0x10;
            } else {
                {
                    u8 g = u->u.ugauge + 1;
                    u->u.ugauge = g;
                    fn_8002600C(log, 0x31, (s8)g);
                }
                fn_8006DCF0(u, log);
                lbl_803C8E80.flags |= 0x800;
            }
        }
        u->u.ff = gain;
        if (!fn_801204E8(u)) {
            u->u.ff = 0xFF;
        }
    }
}
}
