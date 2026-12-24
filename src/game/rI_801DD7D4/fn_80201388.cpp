/* Two of the information boxes of the shop screens: the drawing of the item line with its remaining and full number of
   uses (fn_80200E50, table lbl_8038E120), and the drawing of the arrows (fn_80201388) and the input (fn_80201508) of the
   box that asks how many to buy (table lbl_8038E0E0; its text is drawn by fn_80201110).
   They are not in fn_80200E50.cpp because that file also feeds other link units, and the string pool (shopinfo_str.h)
   belongs to this one only. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#include "game/rI_801DD7D4/shopinfo_str.h"
#pragma auto_inline off

extern "C" {
extern VO0N* lbl_804CB5B8; /* the pad: v3C repeated, v48 pressed buttons */
int fn_800CB0FC(int, f32);
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E720(f32);
#if TARGET_PC
FE10_PROTO void fn_8007E174(p32arg, int);
#else
void fn_8007E174(int, int);
#endif
void fn_801E6DA0(int, int, int, const char*, ...);
void fn_80253EE4(const char*, f32);
extern char lbl_803E7290[];
#if TARGET_PC
FE10_PROTO char * fn_80110F08(void*);
#else
int fn_80110F08(void*);
#endif
u64* fn_801116B8(void*);
void fn_8007E7B4(void);
void fn_8007E7E8(int);
struct DB { u8 pad[0x44]; };
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
typedef struct UI { u8 pad[0x16]; u16 x16; u8 p18[3]; u8 x1b; } UI;
typedef struct UU { UI* x0; u8 x4; u8 p:2; u8 c:1; u8 b:1; u8 q:4; } UU;
typedef struct WU { u8 pad[0x1e]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; UU* x40; } WU;
static inline void dr2(WU* o, int x, int y2) {
    fn_801E6DA0((s16)(x + 0xa8), (s16)y2, 0x31, "%2d/", o->x40->x4);
    fn_801E6DA0((s16)(x + 0xcb), (s16)y2, 0x28, "%2d", o->x40->x0 ? o->x40->x0->x1b : 0);
}
void fn_80200E50(WU* o) {
    ((VO0N*)o)->v18();
    if (o->x40 != NULL) {
        s16 x = o->x1e;
        s16 y = o->x20;
        int dy;
        int col;
        int y2;
        s16 w;
        fn_8007E154();
        fn_8007E720(-1.0f);
        fn_8007E174(0, (u16)(o->x38 | 3));
        fn_8007E164();
        col = 0x31;
        if (o->x40->c) {
            col = 0x32;
        }
        w = ((DV*)lbl_803E7290)->v4C();
        dy = (0x20 - fn_800CB0FC(-1, 1.0f)) >> 1;
        fn_801E6DA0((s16)(x + w), (s16)(y + dy), col, (const char*)fn_80110F08(o->x40));
        if ((*fn_801116B8(o->x40) & 0x1000000000040ULL) == 0 && o->x40->b == 0) {
            y2 = y + ((0x20 - fn_800CB0FC(-1, 1.0f)) >> 1);
            dr2(o, x, y2);
        }
        {
            int d = (0x20 - ((DV*)lbl_803E7290)->v50()) >> 1;
            ((DV*)lbl_803E7290)->v18(x, y + d, (u8)(o->x40->x0 ? o->x40->x0->x16 : 0) + 0x81);
        }
    }
}

class MV {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(int);
    virtual int v30(); virtual int v34(int, int, int, int, int);
};
typedef struct KB2 { u8 pad[0x2d]; u8 x2d; u8 x2e; u8 pad2f[5]; RList l; } KB2;
static inline BOOL kbTest(KB2* a) { return a->x2d != 0 || a->x2e != 0; }
class WS : public MV {
public:
    u8 p4[0x3c];
    int x40;
    int x44;
    s16 x48, x4a;
    u8 x4c;
    u8 p4d[3];
    MV m50;
    u8 p54[8];
    u8 x5c;
    u8 x5d;
    u8 p5e[6];
    s16 x64;
    u8 p66[0x12];
    MV m78;
    u8 p7c[8];
    u8 x84;
    u8 x85;
    u8 p86[6];
    s16 x8c;
};
void fn_80201388(WS* o, KB2* a) {
    ((VO0N*)o)->v18();
    if (o->x40 == 1 && o->x4c != 0 && o->x44 != 0) {
        int sel = 0;
        if (!kbTest(a)) {
            if ((a->l.size != 0 ? a->l.prev->val : NULL) == (RObj*)o) {
                sel = 1;
            }
        }
        if (sel != 0) {
            fn_8007E154();
            fn_8007E720(1.0f);
            fn_8007E164();
            o->v34(0xbc, 0, 0xc, 0x20, sel);
            o->x5c = o->x48 < o->x4a;
            o->x84 = o->x48 > 1;
            o->m50.v2C(0x10);
            o->m78.v2C(0x10);
        }
    }
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E7E8(0x80);
    fn_8007E164();
}

void fn_80201508(WS* o) {
    int k, k2;
    s16 old;
    if (inputBlocked()) {
        return;
    }
    k = lbl_804CB5B8->v3C();
    k2 = lbl_804CB5B8->v48();
    old = o->x48;
    if (k & 0x800008) {
        if (old == o->x4a) {
            if (k == k2) {
                o->x48 = 1;
            }
        } else {
            o->x48 = old + 1;
        }
        if (old != o->x48) {
            o->x5d = 1;
            o->x64 = 0x1e;
        }
    } else if (k & 0x400004) {
        if (old == 1) {
            if (k == k2) {
                o->x48 = o->x4a;
            }
        } else {
            o->x48 = old - 1;
        }
        if (old != o->x48) {
            o->x85 = 1;
            o->x8c = 0x1e;
        }
    }
    if (old != o->x48) {
        fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
    }
}

}
