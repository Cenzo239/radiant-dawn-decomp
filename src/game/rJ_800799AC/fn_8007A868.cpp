/* Per-frame controller probing: replaces each slot's object when the attached device changes. */
#include "game/rJ_800799AC/pad.h"
#include "game/rJ_800799AC/pad_vt.h"

struct WiiData {
    u8 p00[0x5C];
    u8 type; /* 0x5C */
    s8 err;  /* 0x5D */
    u8 p5E[0x840 - 0x5E];
};

/* The pooled .bss of this translation unit (lbl_803D7918, 0x2140 bytes): three objects, reached through one base
   register. The first one carries the DOL label because fn_8007A734 and fn_8007B594 use it by name. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" { extern Pad* lbl_803D7918[4]; extern Pad* lbl_804CB5B8; extern int lbl_804CB5BC; }
#define sStatus ((PadStatus*)((u8*)lbl_803D7918 + 0x10))
#define sData ((WiiData*)((u8*)lbl_803D7918 + 0x40))
#else
extern "C" { Pad* lbl_803D7918[4]; }    /* +0x00 */
static PadStatus sStatus[4];            /* +0x10 */
static WiiData sData[4];                /* +0x40 */
extern "C" {
Pad* lbl_804CB5B8; /* the controller the game reads, one of lbl_803D7918 */
int lbl_804CB5BC;  /* flags: 1 the Wii Remote is held sideways, 2 rumble on, 4 no rumble with a Classic Controller */
}
#endif
#define sPads lbl_803D7918

extern "C" {

int OSDisableInterrupts(void);
void OSRestoreInterrupts(int level);
void* fn_80079940(int size, int align);
s8 fn_80336D18(int i, u32* type);
int fn_8030CBF8(int i, void* data, int n);
void fn_8030D66C(int i);
void fn_8030AAF4(int i);
void fn_803231C0(PadStatus* s);
void fn_80322E50(u32 mask);
void* fn_8007A4FC(int size);
int fn_8007A504(void* p);
void fn_80323064(void);
void* memset(void* p, int v, u32 n);
void SISetSamplingRate(int r);
void fn_8032FAD0(void);
void fn_80335A94(void* a, void* b);
void fn_8030D310(void);
int fn_80337348(void);

}

struct IntGuard {
    IntGuardVt* vt;
    int level;
    IntGuard() {
        vt = &lbl_80380F00;
        level = OSDisableInterrupts();
    }
    ~IntGuard() {
        vt = &lbl_80380F00;
        OSRestoreInterrupts(level);
    }
};

static inline void REPLACE(Pad*& slot, int i, PadVt* vtbl, int kind) {
    IntGuard g;
    Pad* p;
    if (slot != 0) {
        slot->v08(1);
    }
    p = (Pad*)fn_80079940(0x5C, 0x40);
    if (p != 0) {
        *(PadVt**)p = &lbl_80380E14;
        p->f4 = 4;
        p->f8 = 4;
        p->v0C(i);
        *(PadVt**)p = vtbl;
        p->vD0(kind);
        p->vD4(p->v14());
        fn_8030D66C(i);
        fn_8030AAF4(i);
    }
    slot = p;
}

/* The ClampStick of the SDK's PADClamp, without the dead-zone subtraction */
static inline void ClampStick(s8* px, s8* py, s8 max, s8 xy, s8 min) {
    int d;
    int signY;
    int signX;
    int y;
    int x;
    x = *px;
    y = *py;

    if (0 <= x) {
        signX = 1;
    } else {
        signX = -1;
        x = -x;
    }

    if (0 <= y) {
        signY = 1;
    } else {
        signY = -1;
        y = -y;
    }

    if (x <= min) {
        x = 0;
    }
    if (y <= min) {
        y = 0;
    }

    if (x == 0 && y == 0) {
        *px = *py = 0;
        return;
    }

    if (xy * y <= xy * x) {
        d = xy * x + (max - xy) * y;
        if (xy * max < d) {
            x = (s8)(xy * max * x / d);
            y = (s8)(xy * max * y / d);
        }
    } else {
        d = xy * y + (max - xy) * x;
        if (xy * max < d) {
            x = (s8)(xy * max * x / d);
            y = (s8)(xy * max * y / d);
        }
    }

    *px = (s8)(signX * x);
    *py = (s8)(signY * y);
}

static inline void ClampTrigger(u8* trigger, u8 min, u8 max) {
    if (*trigger <= min) {
        *trigger = 0;
    } else if (max < *trigger) {
        *trigger = max;
    }
}

extern "C" {

#pragma use_lmw_stmw on
static inline void mkPad(Pad*& slot, int i) {
    Pad* p;
    if (slot != 0) {
        if (slot != 0) {
            slot->v08(1);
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
    slot = p;
}
void fn_8007A528(void) {
    int i;
    fn_80323064();
    memset(sStatus, 0, 0x30);
    SISetSamplingRate(1);
    fn_8032FAD0();
    fn_80335A94(fn_8007A4FC, fn_8007A504);
    fn_8030D310();
    memset(sData, 0, 0x2100);
    for (i = 0; i < 4; i++) {
        mkPad(sPads[i], i);
    }
    if (fn_80337348() != 0) {
        lbl_804CB5BC |= 2;
    }
    lbl_804CB5BC |= 1;
    lbl_804CB5B8 = sPads[0];
}

/* Bit of each channel in the mask that fn_80322E50 (PADReset) takes */
static const u32 sChanBit[4] = {0x80000000, 0x40000000, 0x20000000, 0x10000000};

void fn_8007A868(void) {
u32 conn = 0;
u32 reset;
Pad** pp;
int i;
    pp = sPads;
    for (i = 0; i < 4; i++, pp++) {
        (*pp)->vB0(-1);
    }
    for (i = 0; i < 4; i++) {
        u32 type = 0xFF;
        WiiData* w = &sData[i];
        int n;
        w->err = fn_80336D18(i, &type);
        w->type = type;
        n = fn_8030CBF8(i, w, 0x10);
        if (w->err == 0 && n <= 0) {
            w->err = -2;
        }
        switch (w->err) {
        case 0:
            switch (w->type) {
            case 0xFB:
            case 0xFC:
            case 0xFF:
                w->type = 0;
            case 0:
                conn |= 1 << i;
                if (sPads[i]->v14() != 0) {
                    REPLACE(sPads[i], i, &lbl_80380C3C, 0);
                }
                break;
            case 1:
                conn |= 1 << i;
                if (sPads[i]->v14() != 1) {
                    REPLACE(sPads[i], i, &lbl_80380B50, 1);
                }
                break;
            case 2:
                conn |= 1 << i;
                if (sPads[i]->v14() != 2) {
                    REPLACE(sPads[i], i, &lbl_80380A64, 2);
                }
                break;
            case 0xFE:
                break;
            }
            sPads[i]->vB0(0);
            break;
        case -1:
            sPads[i]->vB0(-1);
            break;
        case -2:
            conn |= 1 << i;
            sPads[i]->vB0(-2);
            break;
        case -3:
            conn |= 1 << i;
            sPads[i]->vB0(-3);
            break;
        case -4:
            conn |= 1 << i;
            sPads[i]->vB0(-4);
            break;
        case -5:
        case -6:
            break;
        case -7:
            conn |= 1 << i;
            sPads[i]->vB0(-5);
            break;
        }
    }
    reset = 0;
    fn_803231C0(sStatus);
    for (i = 0; i < 4; i++) {
        PadStatus* s = &sStatus[i];
        ClampStick(&s->stickX, &s->stickY, 72, 47, 15);
        ClampStick(&s->substickX, &s->substickY, 59, 31, 15);
        ClampTrigger(&s->triggerL, 30, 180);
        ClampTrigger(&s->triggerR, 30, 180);
        switch (s->err) {
        case 0:
            if (!(conn & (1 << i))) {
                conn |= 1 << i;
                if (sPads[i]->v14() != 3) {
                    REPLACE(sPads[i], i, &lbl_80380978, 3);
                }
                sPads[i]->vB0(0);
            }
            break;
        case -1:
            reset |= sChanBit[i];
            if (!(conn & (1 << i))) {
                sPads[i]->vB0(-1);
            }
            break;
        case -2:
            if (!(conn & (1 << i))) {
                conn |= 1 << i;
                sPads[i]->vB0(-2);
            }
            break;
        case -3:
            if (!(conn & (1 << i))) {
                conn |= 1 << i;
                sPads[i]->vB0(-3);
            }
            break;
        }
    }
    if (reset != 0) {
        fn_80322E50(reset);
    }
    for (i = 0; i < 4; i++) {
        if (!(conn & (1 << i))) {
            if (sPads[i]->v14() != 4) {
                REPLACE(sPads[i], i, &lbl_80380D28, 4);
            }
        }
    }
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The virtual functions, named here only for the class tables */
void fn_8007A6A8(void); void fn_8007A71C(void); void fn_8007A724(void); void fn_8007A72C(void);
void fn_8007B5A8(void); void fn_8007B5B4(void); void fn_8007B630(void); void fn_8007B664(void);
void fn_8007B694(void); void fn_8007B69C(void); void fn_8007B6A4(void); void fn_8007B800(void);
void fn_8007B814(void); void fn_8007B81C(void); void fn_8007B824(void); void fn_8007B82C(void);
void fn_8007B830(void); void fn_8007BC70(void); void fn_8007BC7C(void); void fn_8007BC84(void);
void fn_8007BC8C(void); void fn_8007BC94(void); void fn_8007BC9C(void); void fn_8007BCA4(void);
void fn_8007BEAC(void); void fn_8007BEB8(void); void fn_8007BEC8(void); void fn_8007BED8(void);
void fn_8007BEE8(void); void fn_8007BEF8(void); void fn_8007BF24(void); void fn_8007BF4C(void);
void fn_8007BF54(void); void fn_8007BF5C(void); void fn_8007BF64(void); void fn_8007BF6C(void);
void fn_8007BF74(void); void fn_8007BF7C(void); void fn_8007BF84(void); void fn_8007BF98(void);
void fn_8007BFA0(void); void fn_8007BFA8(void); void fn_8007BFB0(void); void fn_8007BFC4(void);
void fn_8007BFD8(void); void fn_8007BFE0(void); void fn_8007BFE8(void); void fn_8007BFF0(void);
void fn_8007BFF8(void); void fn_8007C030(void); void fn_8007C06C(void); void fn_8007C0DC(void);
void fn_8007C0E4(void); void fn_8007C304(void); void fn_8007C30C(void); void fn_8007C374(void);
void fn_8007C3BC(void); void fn_8007C468(void); void fn_8007C4B8(void); void fn_8007CA68(void);
void fn_8007CA74(void); void fn_8007CADC(void); void fn_8007CAE4(void); void fn_8007CB2C(void);
void fn_8007CBCC(void); void fn_8007CC1C(void); void fn_8007D418(void); void fn_8007D480(void);
void fn_8007D4C8(void); void fn_8007D568(void); void fn_8007D5B8(void); void fn_8007DDB4(void);
void fn_8007DE1C(void); void fn_8007DE20(void); void fn_8007DE28(void); void fn_8007DE74(void);
void fn_8007DEB4(void); void fn_8007DEC4(void); void fn_8007DED4(void); void fn_8007DEE4(void);

/* Class table of a controller class. Only six functions differ between the classes: the destructor, v20, the three of
 * the rumble (vA4 can it, vA8 start, vAC stop) and vC4, which reads a sample. The rest are those of the base class. */
#define PAD_VT(v08, v20, vA4, vA8, vAC, vC4) { \
    /* 00 */ 0, 0, v08, fn_8007A6A8, fn_8007BFF8, fn_8007A72C, fn_8007BFF0, fn_8007BFE8, \
    /* 20 */ v20, fn_8007BFE0, fn_8007BFD8, fn_8007BFC4, fn_8007BFB0, fn_8007B814, fn_8007BFA8, fn_8007BFA0, \
    /* 40 */ fn_8007BF98, fn_8007DED4, fn_8007B800, fn_8007BF84, fn_8007BC84, fn_8007BC8C, fn_8007BC94, fn_8007BC9C, \
    /* 60 */ fn_8007BF7C, fn_8007BF74, fn_8007BF6C, fn_8007BF64, fn_8007DEC4, fn_8007DEB4, fn_8007BF5C, fn_8007BF54, \
    /* 80 */ fn_8007BF4C, fn_8007BF24, fn_8007BEF8, fn_8007BEE8, fn_8007BED8, fn_8007BC70, fn_8007BEC8, fn_8007BEB8, \
    /* A0 */ fn_8007BEAC, vA4, vA8, vAC, fn_8007B69C, fn_8007B694, fn_8007B664, fn_8007B630, \
    /* C0 */ fn_8007B5A8, vC4, fn_8007B830, fn_8007B6A4, fn_8007A71C, fn_8007A724, fn_8007B824, fn_8007B81C, \
    /* E0 */ fn_8007BC7C, fn_8007BCA4, fn_8007B5B4, \
}

/* GameCube controller */
__declspec(weak) PadVt lbl_80380978 =
    PAD_VT(fn_8007C30C, fn_8007C304, fn_8007C0DC, fn_8007C06C, fn_8007C030, fn_8007C0E4);
/* Classic Controller */
__declspec(weak) PadVt lbl_80380A64 =
    PAD_VT(fn_8007CA74, fn_8007CA68, fn_8007C468, fn_8007C3BC, fn_8007C374, fn_8007C4B8);
/* Wii Remote with Nunchuk */
__declspec(weak) PadVt lbl_80380B50 =
    PAD_VT(fn_8007D418, fn_8007CADC, fn_8007CBCC, fn_8007CB2C, fn_8007CAE4, fn_8007CC1C);
/* Wii Remote */
__declspec(weak) PadVt lbl_80380C3C =
    PAD_VT(fn_8007DDB4, fn_8007CADC, fn_8007D568, fn_8007D4C8, fn_8007D480, fn_8007D5B8);
/* No controller: no rumble, and the reader clears the object */
__declspec(weak) PadVt lbl_80380D28 =
    PAD_VT(fn_8007DE74, fn_8007CADC, fn_8007DE20, fn_8007DE1C, fn_8007B82C, fn_8007DE28);
/* Base class: the destructor and the reader are pure */
__declspec(weak) PadVt lbl_80380E14 =
    PAD_VT(0, fn_8007CADC, fn_8007DE20, fn_8007DE1C, fn_8007B82C, 0);

/* Lock that keeps the interrupts off; other units use it too */
__declspec(weak) IntGuardVt lbl_80380F00 = {0, 0, fn_8007DEE4};
#endif

void fn_8007B2F4(void) {
    int i;
    fn_8007A868();
    for (i = 0; i < 4; i++) {
        Pad* p = sPads[i];
        if (p->v14() != 4) {
            switch (p->vB4()) {
            case 0:
                switch (p->v14()) {
                case 0:
                case 1:
                case 2:
                    p->vC4(&sData[i], &sStatus[i]);
                    break;
                case 3:
                    p->vC4(&sData[i], &sStatus[i]);
                    break;
                }
                break;
            case -1:
                p->vB8();
                break;
            default:
                p->vC0();
                break;
            }
            p->vC8();
            p->vCC();
        }
    }
}

void fn_8007B458(void) {
    int i;
    fn_8007A868();
    for (i = 0; i < 4; i++) {
        Pad* p = sPads[i];
        if (p->v14() != 4) {
            switch (p->vB4()) {
            case 0:
                switch (p->v14()) {
                case 0:
                case 1:
                case 2:
                    p->vC4(&sData[i], &sStatus[i]);
                    break;
                case 3:
                    p->vC4(&sData[i], &sStatus[i]);
                    break;
                }
                break;
            case -1:
                p->vB8();
                break;
            default:
                p->vC0();
                break;
            }
        }
    }
}

#pragma use_lmw_stmw off

}
