/* fn_800EB988: exact (round m34). n is read in a two-level inline (GetN2 -> GetN): as a depth-2 inline local it is coloured after the item handle and before the loop values (r28), while the PopN call stays at function level so the by-value Vec temps keep their stack order. fn_800EBB74 and fn_800EBE80 are in their own files. */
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
extern void fn_800EFEB8(Handle*, int, BtlProc*);
extern Vec fn_800D5C44(Handle*);
extern Vec fn_800D5B4C(Handle*);
extern void fn_800EE61C(const Vec&, int, BtlProc*);
extern void fn_800EB590(BtlProc*);
extern BOOL fn_801CFE78(BSeq*, u16);
extern int fn_801D0214(BSeq*, u16);
extern Handle* fn_801D0784(BSeq*, int);
extern BOOL fn_801CFDEC(BSeq*, u16);
extern BOOL fn_801D012C(BSeq*, u16);
extern void* fn_801D009C(BSeq*, u16);
extern void* fn_8013B9B0(void);
extern void fn_801CE2F4(void*, int, void*);
extern void fn_80102928(void*, int, int, int, int);
extern void fn_80102D70(void*, const char*, int, int);
extern void* fn_80103234(void*, int, int, void*);
extern char* fn_800D621C(BSeq*);
extern void* fn_800E3810(char*, void*);
extern void fn_800E5BB0(void*, UnitObj*);
extern f32 fn_800D5F6C(Handle*);
extern void fn_800E49AC(void*, f32);
extern void fn_802549C4(const char*, const Vec&, f32);

/* Only the per-function check needs this helper: it puts the strings of fn_800EB590 into the pool, in DOL
 * order (lbl_803672A0). */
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
}

static inline void* Act(Handle* h) {
    return h->obj ? h->obj->actor : 0;
}
static inline void PopN(Vec v, int n, BtlProc* p) {
    fn_800EE61C(v, n, p);
}
static inline void Snd(const char* s, const Vec& v) {
    Vec w;
    w = v;
    fn_802549C4(s, w, 0.0f);
}
/* Effects of a hit without damage, the counterpart of fn_800EB590. The DOL has no code of its own for it, only
 * the copy inlined in fn_800EBB74 (see fn_800EBB74.cpp), but its sound name is in the string pool ahead of the
 * strings of fn_800EB988, so the original function stood here. (The linker strips this copy; the prototype
 * keeps it in the merged unit.) */
#pragma push
#pragma force_active off
static void NoDamageFx(BtlProc* p);
static void NoDamageFx(BtlProc* p) {
    char* s = fn_800D621C(p->seq);
    if (s) {
        void* c = fn_800E3810(s, p);
        if (c) {
            fn_800E5BB0(c, p->h2->obj);
            fn_800E49AC(c, fn_800D5F6C(p->h2));
        }
    }
    Snd("SFX_BMP_NO_DAMAGE1", fn_800D5B4C(p->h2)); /* 0xb7 */
    lbl_804CB5B8->Rumble(4);
}
#pragma pop
#define OUCH "\x8d""\\\x82""\xa6""" /* 0xca */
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
static inline s16 GetN(BtlProc* p) { s16 n = p->h2->unkE; return n; }
static inline s16 GetN2(BtlProc* p) { return GetN(p); }
#pragma use_lmw_stmw on
void fn_800EB988(BtlProc* p) {
    void* b = Act(p->h2);
    s16 n = GetN2(p);
    fn_800EFEB8(p->h2, n, p);
    if (p->b40 != 2) {
        PopN(fn_800D5C44(p->h2), n, p);
    }
    fn_800EB590(p);
    Notify(p);
    if (b) {
        if (p->b48 >= 0) {
            fn_80102928(b, p->b48, 2, 0, 0);
            fn_80102D70(b, OUCH, 8, 0);
        }
        fn_80103234(b, 1, 2, p);
    }
}
#pragma use_lmw_stmw off
}
