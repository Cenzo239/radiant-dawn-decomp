/* Controller system setup. */
#include "game/rJ_800799AC/pad.h"
#include "game/rJ_800799AC/pad_vt.h"

struct PadData {
    Pad* pads[4];        /* 0x00 */
    u8 status[4][0xC];   /* 0x10 */
    u8 data[4][0x840];   /* 0x40 */
};

extern "C" {

extern PadData lbl_803D7918;
extern int lbl_804CB5BC;
extern Pad* lbl_804CB5B8;
void* fn_80079940(int size, int align);
void fn_80079978(void* p);
void* fn_8007A4FC(int size);
int fn_8007A504(void* p);
void fn_80323064(void);
void* memset(void* p, int v, u32 n);
void SISetSamplingRate(int r);
void fn_8032FAD0(void);
void fn_80335A94(void* a, void* b);
void fn_8030D310(void);
void fn_8030D66C(int i);
void fn_8030AAF4(int i);
int fn_80337348(void);

void* fn_8007A4FC(int size) {
    return fn_80079940(size, 0x40);
}

int fn_8007A504(void* p) {
    fn_80079978(p);
    return 1;
}

/* Controller object fields */
void fn_8007A6A8(u8* o, int v) {
    *(int*)(o + 0xC) = v;
    *(int*)(o + 0x10) = 0;
    *(int*)(o + 0x14) = 0;
    *(int*)(o + 0x18) = 0;
    *(int*)(o + 0x1C) = 0;
    *(int*)(o + 0x20) = 0;
    *(int*)(o + 0x24) = 0;
    *(int*)(o + 0x28) = 0;
    *(int*)(o + 0x2C) = 0;
    *(int*)(o + 0x30) = 0;
    *(int*)(o + 0x34) = 0;
    *(s16*)(o + 0x44) = 0;
    *(s16*)(o + 0x46) = 0;
    *(s16*)(o + 0x48) = 0;
    *(s16*)(o + 0x4A) = 0;
    *(s16*)(o + 0x4C) = 0;
    *(s16*)(o + 0x4E) = 0;
    *(s16*)(o + 0x50) = 0;
    *(s16*)(o + 0x52) = 0;
    *(int*)(o + 0x38) = 0xC;
    *(int*)(o + 0x3C) = 4;
    *(int*)(o + 0x40) = 0x23;
    *(int*)(o + 0x54) = 0;
    *(int*)(o + 0x58) = 0;
}

void fn_8007A71C(u8* o, int v) {
    *(int*)(o + 4) = v;
}

void fn_8007A724(u8* o, int v) {
    *(int*)(o + 8) = v;
}

int fn_8007A72C(u8* o) {
    return *(int*)(o + 4);
}

#pragma use_lmw_stmw on
void fn_8007A734(void) {
    Pad* p;
    Pad** pp = lbl_803D7918.pads;
    int i;
    for (i = 0; i < 4; i++) {
        if (*pp != 0) {
            if (*pp != 0) {
                (*pp)->v08(1);
            }
        }
        p = (Pad*)fn_80079940(0x5C, 0x40);
        if (p != 0) {
            *(PadVt**)p = &lbl_80380E14;
            p->f4 = 4;
            p->f8 = 4;
            p->v0C(i);
            *(PadVt**)p = &lbl_80380D28;
            p->vD0(4);
            p->vD4(p->v14());
            fn_8030D66C(i);
            fn_8030AAF4(i);
        }
        *pp = p;
        pp++;
    }
}
#pragma use_lmw_stmw off

void fn_8007A83C(int m) {
    lbl_804CB5BC |= m;
}

void fn_8007A84C(int m) {
    lbl_804CB5BC &= ~m;
}

int fn_8007A85C(int m) {
    return lbl_804CB5BC & m;
}

}
