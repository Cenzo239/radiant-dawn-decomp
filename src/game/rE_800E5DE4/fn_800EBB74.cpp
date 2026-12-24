#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

class Pad {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void Rumble(int);
};

typedef struct BSeq { u8 pad[2]; s16 kind; u8 pad4[7]; u8 bB; u8 nC; u8 padD; u16 ids[1]; } BSeq;
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
    void* v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
    u8 pad41[4];
    s8 b45;       /* 0x45 */
    s8 b46;       /* 0x46 */
    u8 pad47;
    s8 b48;       /* 0x48 */
    s8 b49;       /* 0x49 */
} BtlProc;
typedef struct HObj { u8 pad[0x48B]; u8 b48B; } HObj;

extern "C" {
extern Pad* lbl_804CB5B8;
extern Vec fn_800D5C44(Handle*);
extern Vec fn_800D5B4C(Handle*);
extern void fn_800EE1BC(const Vec&, BtlProc*);
extern void fn_800EDE14(const Vec&, BtlProc*);
extern BOOL fn_801CFE78(BSeq*, u16);
extern int fn_801D0214(BSeq*, u16);
extern Handle* fn_801D0784(BSeq*, int);
extern BOOL fn_801CFDEC(BSeq*, u16);
extern BOOL fn_801D012C(BSeq*, u16);
extern void* fn_801D009C(BSeq*, u16);
#if TARGET_PC
extern FE10_PROTO ptr32<void> fn_8013B9B0(void);
#else
extern void* fn_8013B9B0(void);
#endif
extern void fn_801CE2F4(void*, int, void*);
#if TARGET_PC
extern FE10_PROTO void fn_80102928(void*, int, int, int, p32arg);
extern FE10_PROTO void fn_80102D70(void*, const char*, p32arg, p32arg);
#else
extern void fn_80102928(void*, int, int, int, int);
extern void fn_80102D70(void*, const char*, int, int);
#endif
extern void* fn_80103234(void*, int, int, void*);
extern char* fn_800D621C(BSeq*);
extern void* fn_800E3810(char*, void*);
extern void fn_800E5BB0(void*, UnitObj*);
extern f32 fn_800D5F6C(Handle*);
extern void fn_800E49AC(void*, f32);
extern void fn_802549C4(const char*, const Vec&, f32);

/* Only the per-function check needs this helper: it puts the strings of the functions before into the pool,
 * in DOL order (lbl_803672A0). */
#pragma pool_strings on
#pragma readonly_strings on
void pool_72a0() {
    const char* volatile s;
    s = "SFX_BMP_DAMAGE_DOOR_FINISH1"; /* 0x0 */
    s = "SFX_BMP_DAMAGE_DOOR1"; /* 0x1c */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x31 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x48 */
    s = "SFX_BMP_DAMAGE_UP1"; /* 0x5f */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x72 */
    s = "SFX_BMP_DAMAGE_SPECIAL2"; /* 0x87 */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x9f */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0xb7 */
    s = "\x8d""\\\x82""\xa6"""; /* 0xca */
}

#define OUCH "\x8d""\\\x82""\xa6"""
static inline void* Act(Handle* h) {
    return h->obj ? h->obj->actor : 0;
}
static inline void Pop1(Vec v, BtlProc* p) {
    fn_800EE1BC(v, p);
}
static inline void Pop2(Vec v, BtlProc* p) {
    fn_800EDE14(v, p);
}
static inline void Snd(const char* s, const Vec& v) {
    Vec w;
    w = v;
    fn_802549C4(s, w, 0.0f);
}
static inline void Item(BtlProc* p, u16 id) {
    if (fn_801CFE78(p->seq, id)) {
        Handle* h = fn_801D0784(p->seq, fn_801D0214(p->seq, id));
        if ((!fn_801CFDEC(p->seq, id) || (int)p->seq->bB == 1) && h && fn_801D012C(p->seq, id)) {
            void* a = fn_801D009C(p->seq, id);
            HObj* o = (HObj*)h->obj;
            void* b = fn_8013B9B0();
            if (o->b48B) {
                fn_801CE2F4(a, 9, b);
            } else {
                fn_801CE2F4(a, 10, b);
            }
        }
    }
}
static inline void Notify(BtlProc* p) {
    int i;
    for (i = 0; i < p->seq->nC; i++) {
        Item(p, p->seq->ids[i]);
    }
    p->b45++;
    p->b46++;
}
/* Effects of a hit without damage, the counterpart of fn_800EB590 (see fn_800EB988.cpp). */
static inline void NoDamageFx(BtlProc* p) {
    char* s = fn_800D621C(p->seq);
    if (s) {
        void* c = fn_800E3810(s, p);
        if (c) {
            fn_800E5BB0(c, p->h2->obj);
            fn_800E49AC(c, fn_800D5F6C(p->h2));
        }
    }
    Snd("SFX_BMP_NO_DAMAGE1", fn_800D5B4C(p->h2));
    lbl_804CB5B8->Rumble(4);
}
void fn_800EBB74(BtlProc* p) {
    void* a = Act(p->h1);
    void* b = Act(p->h2);
    if (p->b40 != 2) {
        if (p->seq->kind == 0x70) {
            Pop1(fn_800D5C44(p->h2), p);
        } else {
            Pop2(fn_800D5C44(p->h2), p);
        }
    }
    NoDamageFx(p);
    Notify(p);
    if (b) {
        if (p->b48 >= 0) {
            fn_80102928(b, p->b48, 2, 0, 0);
            fn_80102D70(b, OUCH, 8, 0);
        }
        fn_80103234(b, 1, 2, p);
    }
    if (a && p->b49 >= 0) {
        fn_80102928(a, p->b49, 2, 0, 0);
        fn_80102D70(a, OUCH, 8, 0);
        p->b46 = 0;
    }
}

}
