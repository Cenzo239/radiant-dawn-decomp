/* Pages of the "assign skill" screen, called by its process script (lbl_8038FF24, fn_80226410.cpp):
 *   fn_80225DB4 (0x2E8, label 4)    brings the unit list up
 *   fn_8022609C (0x374, label 5)    input of the unit list
 *   fn_80226DF8 (0x560, label 9)    input of the list of skills the unit can learn
 *   fn_80228118 (0x4F4, label 0xE)  input of the list of skills the unit has
 * Child widgets by id: 0x80 caption, 0x81 unit list, 0x82 the unit's skills, 0x83 name, 0x84 panel, 0x85 skill list,
 * 0x87 question, 0x88 item; -0x1000 is the help bar.
 *
 * The strings are literals: together with those of the other files of the unit the compiler pools them into one object
 * (lbl_80371E1C). Exact; names and fields are guesses. */
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/assign_skill.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int); /* child widget by id */
void fn_801E5734(void*, void*);
void fn_801E518C(void*, void*, int, f32);
void fn_801E495C(void*, void*, void*, int);
f32 fn_801E3468(void*);
void fn_801EA538(void*, void*);
void fn_801E5954(void*);
void fn_801E6D50(void*, void*);
void fn_801E6B64(const char*, void*, f32, f32); /* shows a message at a position */
void fn_80083B78(void*);                        /* next command of the script */
void fn_80083DC4(void*, int);                   /* goes to a label of the script */
void fn_80253EE4(const char*, f32);             /* plays a sound */
void fn_800451D4(void*, void*);
void** fn_8022291C(void*);
void* fn_80223998(void*);
void* fn_8011A0A8(void*);
void* fn_8011A158(void*);
int fn_8011B8A4(void*);
int fn_8011B680(void*, void*);
int fn_80119F24(void*, void*);
int fn_80127A90(void*);
int fn_80129A8C(void*);
int fn_80060754(void*);
int* fn_801059B0(void);
int fn_80105194(void*);
int fn_801A2224(void*);
void fn_801A1CFC(void*);
#if TARGET_PC
FE10_PROTO void fn_801E6C44(void*, void*, p32arg);
FE10_PROTO void fn_801A1DCC(void*, p32arg, f32, f32);
FE10_PROTO void fn_801A1AC4(void*, void*, p32arg, f32, f32);
#else
void fn_801E6C44(void*, void*, int);
void fn_801A1DCC(void*, int, f32, f32);
void fn_801A1AC4(void*, void*, int, f32, f32);
#endif
struct Ms { u32 fl; u8 p[0x100]; };
extern Ms lbl_8041EB20;         /* the help window */
extern u8 lbl_803CA870[0x130];  /* 0x0 unit, 0x18 skill, 0x1c line of the unit list */
extern u8 lbl_803CAB38[];
extern VO0N* lbl_804CB5B8;

struct XY { s16 x, y; };
/* The virtual functions of the widgets this file calls. */
class Wv {
public:
    virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); virtual int v34(void*);
    virtual int v38(); virtual u32 v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C();
    virtual int v50(void*);
};
struct Wy {
    void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8];
    u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; void* a54; u8 p58[8]; u8 a60;
};
struct C0 { void* vt; int rc; };
struct HH { u8 p[0x64]; const char* a64; };

static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)fn_801E5640(s, id_, 0); if (v == NULL) { v = s->fld; fn_801E5448(s, v); }

struct S4 { u8 p[0x44]; Wy* a44; Wy* a48; Wy* a4c; Wy* a50; };
void fn_80225DB4(S4* s) {
    Wy* a;
    Wy* b;
    f32 v3, v2, v1, v0;
    FIND(a, 0x81, a44)
    if (a->y != 0x1c) mv(s, a, a->x, 0x1c, 1);
    CHAIN(a, a34, fn_801E3468, v0, v1, v2, v3)
    if (1.0f != v0) fn_801E518C(s, a, 1, 1.0f);
    FIND(b, 0x82, a4c)
    if (b->x != 0x20) mv(s, b, 0x20, b->y, 0);
    ((Wv*)b)->v34(fn_801E7A28(a));
    b->a4c = 0;
    b->a60 = 0;
    FIND(b, 0x84, a50)
    if (b->x != 0x12a) mv(s, b, 0x12a, b->y, 0);
    fn_801EA538(b, fn_801E7A28(a));
    FIND(b, 0x83, a48)
    if (b->x != 0x150) mv(s, b, 0x150, b->y, 0);
    *(void**)((u8*)b + 0x50) = fn_801E7A28(a);
    {
        Wy* t = (Wy*)fn_801E5640(s, 0x80, 0);
        t->a40 = "MESS_EDU_SKL_SELECTUNIT";
        fn_801E5734(s, a);
    }
    setHelpR(s, "MESS_EDU_SKL_HELP00");
}

/* The position v30 and v3C return in one register. */
static inline XY mk(u32 r) { XY q; q.x = r >> 16; q.y = r; return q; }
static inline void mv6i(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E495C(s, w, &p, f); }
static inline void mv6j(void* s, Wy* w, s16 x, s16 y, int f) { mv6i(s, w, x, y, f); }
static inline void mv6(void* s, Wy* w, s16 x, s16 y, int f) { mv6j(s, w, x, y, f); }
static inline void fz(void* s, Wy* a) {
    f32 v0, v1, v2, v3;
    Wy* r; Wy* q; Wy* p; Wy* t2;
    v0 = a->a34; p = a->parent;
    if (p) { v1 = p->a34; q = p->parent; if (q) { v2 = q->a34; r = q->parent; if (r) { v3 = r->a34; t2 = r->parent; if (t2) { v3 *= fn_801E3468(t2); } v2 *= v3; } v1 *= v2; } v0 *= v1; }
    if (0.5f != v0) fn_801E518C(s, a, 0, 0.5f);
}
struct SS { u8 p[0x40]; u8 a40; };
void fn_8022609C(SS* s) {
/*P*/
    Wy* a;
    Wy* b;
    Wy* c;
    Wy* d;
    void* f;
/*E*/
    a = (Wy*)fn_801E5640(s, 0x81, 0);
    b = (Wy*)fn_801E5640(s, 0x82, 0);
    c = (Wy*)fn_801E5640(s, 0x84, 0);
    d = (Wy*)fn_801E5640(s, 0x83, 0);
    f = fn_801E7A28(a);
    a->a50 = 1;
    fn_801E5954(s);
    if (f != fn_801E7A28(a)) {
        f = fn_801E7A28(a);
        fn_801EA538(c, f);
    }
    ((Wv*)b)->v34(f);
    *(void**)((u8*)d + 0x50) = f;
    if (inputBlocked()) return;
    {
        int k = lbl_804CB5B8->v48();
        if ((k & 0x400) && f != NULL) {
            if (((Wv*)a)->v50(f) == 0) {
                XY p = mk(((Wv*)a)->v3C());
                f32 x = p.x;
                f32 y = p.y;
                fn_801E6B64("MH_EDU_SKL_NONE_NG", s, x, y);
            } else {
                fn_800451D4(lbl_803CA870, f);
                *(int*)(lbl_803CA870 + 0x1c) = (s8)*(s16*)((u8*)a + 0x5a);
                fz(s, a);
                mv6(s, c, 0x17e, c->y, 0);
                b->a60 = 1;
                fn_80083DC4(s, 6);
                fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            }
        } else if ((k & 0x2000) && f != NULL) {
            fn_801E6C44(f, s, 1);
            s->a40 = 5;
            fn_80083DC4(s, 0x11);
        } else if ((k & 0x1000) && f != NULL) {
            fn_801E6D50(f, s);
            s->a40 = 5;
            fn_80083DC4(s, 0x12);
        } else if (k & 0x800) {
            fn_80083DC4(s, 0x13);
            fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        }
    }
}

/* Slides a child out to x, at its height. The nesting of the calls decides the order of the stack slots. */
#if TARGET_PC
extern "C++" { /* Host: clang requires C++ linkage for templates (the file is inside extern "C") */
#endif
template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
template <class T> static inline void mvR1(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 1); }
template <class T> static inline void mvRa(void* s, T*& w, s16 x) { mvR1(s, w, x); }
#if TARGET_PC
}
#endif
static inline void rel2(Wy*& w) {
    C0* p = (C0*)w;
    if (p) {
        if (--p->rc == 0 && p) ((Wv*)p)->v08(1);
        w = 0;
    }
}
struct Skill { u8 p[0x1c]; u8 a1c; u8 p1d; u8 a1e; u8 p1f; u8 a20; }; /* 0x1c index, 0x1e capacity it takes, 0x20 can be removed */
struct S24 { u8 p[0x54]; Wy* a54; Wy* a58; };
void fn_80226DF8(S24* s) {
/*P*/
    u8* g;
    Skill* cur;
    int k;
/*E*/
    *((u8*)s->a54 + 0x54) = 1;
    g = *(u8**)lbl_803CA870;
    cur = (Skill*)fn_80223998(s->a54);
    fn_801E5954(s);
    if (cur != fn_80223998(s->a54)) {
        cur = (Skill*)fn_80223998(s->a54);
        if (fn_801A2224(&lbl_8041EB20) != 0) {
            if (cur != NULL) {
                XY p = mk(((Wv*)s->a54)->v3C());
                fn_801A1DCC(&lbl_8041EB20, (int)fn_8011A0A8(cur), p.x, p.y);
            } else {
                fn_801A1CFC(&lbl_8041EB20);
            }
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    s->a58->a40 = cur != NULL ? (const char*)fn_8011A158(cur) : NULL;
    if ((k & 0x400) && cur != NULL && fn_801A2224(&lbl_8041EB20) == 0) {
        k = fn_80127A90(g);
        k -= fn_8011B8A4(g + 0x12c);
        if (k < 0) k = 0;
        if (fn_8011B680(g + 0x12c, cur) != 0) {
            XY p = mk(((Wv*)s->a54)->v3C());
            fn_801E6B64("MH_EDU_SKL_DUP_NG", s, p.x, p.y);
        } else if (k < cur->a1e) {
            XY p = mk(((Wv*)s->a54)->v3C());
            fn_801E6B64("MH_EDU_SKL_CAPACITY_NG", s, p.x, p.y);
        } else if (fn_80119F24(cur, g) == 0) {
            XY p = mk(((Wv*)s->a54)->v3C());
            fn_801E6B64("MH_EDU_SKL_ITEM_NG", s, p.x, p.y);
        } else {
            *(int*)(lbl_803CA870 + 0x18) = cur->a1c;
            mvRi(s, s->a54, 0x191);
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            fn_80083B78(s);
        }
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0 && cur != NULL) {
        XY p = mk(((Wv*)s->a54)->v3C());
        fn_801A1AC4(&lbl_8041EB20, s, (int)fn_8011A0A8(cur), p.x, p.y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        mvRa(s, s->a54, 0x191);
        rel2(s->a54);
        mvRj(s, s->a58, 0x198);
        rel2(s->a58);
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083DC4(s, 6);
    }
}

static inline void* curOf(void* a) { void* r; if (fn_8022291C(a) != NULL) { r = *fn_8022291C(a); } else { r = NULL; } return r; }
static inline BOOL canUse(void) {
    if (fn_80060754(lbl_803CAB38) != 0 && fn_80105194(fn_801059B0()) >= 0) return 1;
    return ((u32)fn_80129A8C(*(void**)lbl_803CA870) >> 31) ^ 1;
}
struct S14 { u8 p[0x58]; C0* a58; };
void fn_80228118(S14* s) {
    void* a;
    Wy* w;
    Skill* cur;
    int k;
    a = fn_801E5640(s, 0x82, 0);
    w = (Wy*)fn_801E5640(s, 0x87, 0);
    ((Wy*)a)->a4c = 1;
    cur = (Skill*)curOf(a);
    fn_801E5954(s);
    if (cur != curOf(a)) {
        cur = (Skill*)curOf(a);
        if (fn_801A2224(&lbl_8041EB20) != 0) {
            if (cur != NULL) {
                XY p = mk(((Wv*)a)->v30());
                fn_801A1DCC(&lbl_8041EB20, (int)fn_8011A0A8(cur), p.x, p.y);
            } else {
                fn_801A1CFC(&lbl_8041EB20);
            }
        }
    }
    w->a40 = (const char*)cur;
    ((Wy*)s->a58)->a40 = cur != NULL ? (const char*)fn_8011A158(cur) : NULL;
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && cur != NULL && fn_801A2224(&lbl_8041EB20) == 0) {
        if (cur->a20 == 0) {
            XY p = mk(((Wv*)a)->v30());
            fn_801E6B64("MH_EDU_SKL_FIXED_NG", s, p.x, p.y);
        } else if (fn_8011A158(cur) != NULL && !canUse()) {
            XY p = mk(((Wv*)a)->v30());
            fn_801E6B64("MH_EDU_SKL_ITEMCAP_NG", s, p.x, p.y);
        } else {
            *(int*)(lbl_803CA870 + 0x18) = cur->a1c;
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            fn_80083B78(s);
        }
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0 && cur != NULL) {
        XY p = mk(((Wv*)a)->v30());
        fn_801A1AC4(&lbl_8041EB20, s, (int)fn_8011A0A8(cur), p.x, p.y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        mv6(s, w, 0x191, w->y, 0);
        mvR(s, s->a58, 0x198);
        {
            C0* p = s->a58;
            if (p) {
                if (--p->rc == 0 && p) ((Wv*)p)->v08(1);
                s->a58 = 0;
            }
        }
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083DC4(s, 6);
    }
}
}
