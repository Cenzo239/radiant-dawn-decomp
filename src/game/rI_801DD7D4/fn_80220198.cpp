/* Three steps of the bonus experience screen (script lbl_8038FC40 in fn_8021F5C4.cpp), in address order: the input of the unit
   list, the input of the panel that asks for the experience, and the question. Class, field and local names are
   guesses. */
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/assign_exp_str.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E518C(void*, void*, int, f32);
f32 fn_801E3468(void*);
void fn_80083B78(void*);
void fn_80083DC4(void*, int);
extern u8 lbl_803CA870[0x130];
struct XY { s16 x, y; };
struct Wy { void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; void* a54; u8 p58[8]; u8 a60; u8 p61[7]; u8 a68; u8 p69[0x13]; void* a7c; int a80; };

void fn_801E5954(void*);
void fn_80253EE4(const char*, f32);
extern VO0N* lbl_804CB5B8;
extern u8 lbl_803CAB38[];
#if TARGET_PC
FE10_PROTO void fn_801E6C44(void*, void*, p32arg);
#else
void fn_801E6C44(void*, void*, int);
#endif
void fn_801E6D50(void*, void*);
void fn_800451D4(void*, void*);
void fn_801E6B64(const char*, void*, f32, f32);
int fn_801204E8(void*);
#if TARGET_PC
FE10_PROTO f32 fn_8021DA10(void*, p32arg);
#else
f32 fn_8021DA10(void*, int);
#endif
f32 fn_80062850(void*);
class SV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); virtual int v38(); virtual u32 v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*); };
struct SS { u8 p[0x40]; u8 a40; };
static inline void popup(const char* m, void* s, XY p) { f32 x = p.x; f32 y = p.y; fn_801E6B64(m, s, x, y); }
static inline XY mk(u32 r) { XY q; q.x = r >> 16; q.y = r; return q; }
static inline void fz(void* s, Wy* a) {
    f32 v0, v1, v2, v3;
    Wy* r; Wy* q; Wy* p; Wy* t2;
    v0 = a->a34; p = a->parent;
    if (p) { v1 = p->a34; q = p->parent; if (q) { v2 = q->a34; r = q->parent; if (r) { v3 = r->a34; t2 = r->parent; if (t2) { v3 *= fn_801E3468(t2); } v2 *= v3; } v1 *= v2; } v0 *= v1; }
    if (0.5f != v0) fn_801E518C(s, a, 0, 0.5f);
}
/* Input in the unit list: a unit at the level limit, or without enough bonus experience for one point, is refused. */
void fn_80220198(SS* s) {
/*P*/
    Wy* a;
    Wy* b;
    Wy* c;
    void* f;
/*E*/
    a = (Wy*)fn_801E5640(s, 0x81, 0);
    b = (Wy*)fn_801E5640(s, 0x82, 0);
    c = (Wy*)fn_801E5640(s, 0x83, 0);
    f = fn_801E7A28(a);
    a->a50 = 1;
    fn_801E5954(s);
    if (f != fn_801E7A28(a)) f = fn_801E7A28(a);
    b->a40 = (const char*)f;
    c->a40 = (const char*)f;
    if (inputBlocked()) return;
    {
        int k = lbl_804CB5B8->v48();
        if ((k & 0x400) && f != NULL) {
            if ((u8)fn_801204E8(f) == 0) {
                popup("MH_EDU_EXP_LIMIT_NG", s, mk(((SV*)a)->v3C()));
            } else {
                f32 need = fn_8021DA10(f, 1);
                if (fn_80062850(lbl_803CAB38) < need) {
                    popup("MH_EDU_EXP_BONUS_NG", s, mk(((SV*)a)->v3C()));
                } else {
                    fn_800451D4(lbl_803CA870, f);
                    *(int*)(lbl_803CA870 + 0x1c) = (s8)*(s16*)((u8*)a + 0x5a);
                    fz(s, a);
                    fn_80083DC4(s, 6);
                    fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
                }
            }
        } else if ((k & 0x2000) && f != NULL) {
            fn_801E6C44(f, s, 1);
            s->a40 = 5;
            fn_80083DC4(s, 0xe);
        } else if ((k & 0x1000) && f != NULL) {
            fn_801E6D50(f, s);
            s->a40 = 5;
            fn_80083DC4(s, 0xf);
        } else if (k & 0x800) {
            fn_80083DC4(s, 0x10);
            fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        }
    }
}

int fn_801A2224(void*);
void fn_801A1AC4(void*, void*, const char*, f32, f32);
void fn_801A1CFC(void*);
void fn_801E4F50(void*, void*, int);
struct Ms { u32 fl; u8 p[0x100]; };
extern Ms lbl_8041EB20;
struct C0 { void* vt; int rc; };
class LI { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); };
struct S22 { u8 p[0x44]; int a44; u8 p48[0x10]; struct { void* vt; int rc; u8 p8[0x40]; int a48; }* a58; };
/* Input in the panel: takes the experience chosen there, shows or hides its help text, or drops the panel. */
void fn_80220B78(S22* s) {
    int k;
    fn_801E5954(s);
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && s->a58->a48 != 0 && fn_801A2224(&lbl_8041EB20) == 0) {
        s->a44 = s->a58->a48;
        fn_80083B78(s);
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        XY q = mk(((LI*)s->a58)->v30());
        f32 x = q.x; f32 y = q.y;
        fn_801A1AC4(&lbl_8041EB20, s, "MH_EDU_ASSIGN_EXP", x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_801E4F50(s, s->a58, 0);
        {
            C0* p = (C0*)s->a58;
            if (p) {
                if (--p->rc == 0 && p) ((LI*)p)->v08(1);
                s->a58 = 0;
            }
        }
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083DC4(s, 4);
    }
}

void* fn_801E041C(const char*, const char*);
void* fn_800D5448(void*, void*, int);
void fn_800D0AE4(int, int);
struct Sc2 { u8 p[0x58]; struct { u8 p[0x40]; void* a40; f32 a44; int a48; }* a58; };
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
static inline void setHelp(void* s, const char* const& str) { Wi* h = (Wi*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
/* Question: give the unit this much experience? */
void fn_80220DA4(Sc2* s) {
    Wi* t = (Wi*)fn_801E5640(s, 0x80, 0);
    fn_800D0AE4(0, s->a58->a48);
    t->a40 = "MESS_EDU_EXP_ASSIGN_CONFIRM";
    {
        u8* m = (u8*)fn_801E041C(0, 0);
        *(s16*)(m + 8) = 0x180;
        *(s16*)(m + 0xa) = 0x1b;
        m[0x24] = 1;
        fn_800D5448(m, s, 0);
    }
    setHelp(s, "MESS_COMMON_HELP00");
}
}
