/* The steps of the support screen (script lbl_8038F5C8 in fn_80213B4C.cpp) that are small enough to share a file, in address
   order: fn_80213E24, fn_80214618..fn_80215148 without fn_80214C00, and fn_80215828..fn_80216744. The steps in between
   have files of their own. Class, field and local names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/support_str.h"
#pragma auto_inline off
#pragma use_lmw_stmw off

extern "C" {

u8 fn_8012E830(void*);
void* fn_8012E854(void*, int);
void* fn_8012E3A4(void*);
int fn_8012EA2C(void*, int);
void fn_801E40B0(void*, int);
void* fn_801E5640(void*, int, int);
void fn_801E5448(void*, void*);
void fn_801E5734(void*, void*);
void fn_801E459C(void*, void*, void*, int);
void* fn_801E7A28(void*);

class RObj2 { public: virtual void destroy(int); int rc; };
#define REL(f) if (o->f != NULL) { RObj2* r = o->f; if (--r->rc == 0) { if (r != NULL) { r->destroy(1); } } o->f = NULL; }
struct S54 { u8 pad[0x44]; RObj2* a, *b, *c, *d, *e; };
/* End of the screen: releases its widgets. */
void fn_80213E24(S54* o) {
    if (o != NULL) {
        REL(a) REL(b) REL(c) REL(d) REL(e)
        fn_801E40B0(o, 0);
    }
}

struct Wi { u8 p[0xa]; s16 x, y; u8 p2[0x32]; const void* a40; u8 p3[0xc]; u8 b50; u8 p4[3]; void* a54; u8 p5[0xc]; const char* a64; };
struct Sc { u8 p[0x40]; int a40; Wi* a44, *a48, *a4c, *a50, *a54; };
struct Pt { s16 x, y; };

static inline void mv(Sc* s, Wi* w, s16 x, s16 y, int f) { Pt p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
static inline void setHelp(Sc* s, const char* const& str) { Wi* h = (Wi*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }

#define FIND(res, id, fld) res = (Wi*)fn_801E5640(s, id, 0); if (res == NULL) { res = s->fld; fn_801E5448(s, res); }

static inline Wi* findOr(Sc* s, int id, Wi*& w0) { Wi* r = (Wi*)fn_801E5640(s, id, 0); if (r == NULL) { r = w0; fn_801E5448(s, r); } return r; }

/* Filter of the unit list: does the unit have a support partner, or one it can go up with, that is here? */
int fn_80214618(void* u) {
    void* c = fn_8012E3A4(u);
    if (c != NULL) {
        switch (*(u8*)(*(u8**)((u8*)c + 0xf4) + 8)) {
        case 0:
        case 5:
            return 1;
        }
    }
    {
        int i;
        int r;
        int n = fn_8012E830(u);
        r = 0;
        for (i = 0; i < n; i++) {
            void* e = fn_8012E854(u, i);
            if (e != NULL) {
                switch (*(u8*)(*(u8**)((u8*)e + 0xf4) + 8)) {
                case 0:
                case 5:
                    if (fn_8012EA2C(u, i) != 0) {
                        r = 1;
                        goto end;
                    }
                }
            }
        }
    end:
        return r;
    }
}

/* Choice of the unit: brings the list and the three panels back to their places. */
void fn_80214704(Sc* s) {
    Wi* a = findOr(s, 0x81, s->a44);
    Wi* b; Wi* c; Wi* d;
    if (a->y != 0x1c) { Pt p; p.x = a->x; p.y = 0x1c; fn_801E459C(s, a, &p, 1); }
    a->b50 = 0;
    b = findOr(s, 0x83, s->a4c);
    if (b->x != 0x20) mv(s, b, 0x20, b->y, 0);
    b->a40 = fn_801E7A28(a);
    c = findOr(s, 0x87, s->a50);
    if (c->x != 0x12c) mv(s, c, 0x12c, c->y, 0);
    *(void**)((u8*)c + 0x50) = fn_801E7A28(a);
    d = findOr(s, 0x86, s->a54);
    if (d->x != 0x12c) mv(s, d, 0x12c, d->y, 0);
    d->a40 = fn_801E7A28(a);
    {
        Wi* t = (Wi*)fn_801E5640(s, 0x80, 0);
        t->a40 = "MESS_SUPPORT_ASK_SELUNIT";
        fn_801E5734(s, a);
        setHelp(s, "MESS_SUPPORT_HELP00");
    }
}

extern VO0N* lbl_804CB5B8;
void fn_801E495C(void*, void*, void*, int);
void fn_801E5954(void*);
void fn_801E6B64(const char*, void*, f32, f32);
#if TARGET_PC
FE10_PROTO void fn_801E6C44(void*, void*, p32arg);
#else
void fn_801E6C44(void*, void*, int);
#endif
void fn_801E6D50(void*, void*);
void fn_80083DC4(void*, int);
void fn_80083B78(void*);
void fn_80253EE4(const char*, f32);
int fn_801A2224(void*);
extern char lbl_8041EB20[];
class WV { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual u32 v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*);
};
static inline void mv2(Sc* s, Wi* w, s16 x, s16 y, int f) { Pt p; p.x = x; p.y = y; fn_801E495C(s, w, &p, f); }

static inline Pt wpos(WV* a) { u32 r = a->v3C(); Pt p0; p0.x = r >> 16; p0.y = r; return p0; }

/* Input in the unit list. */
void fn_8021491C(Sc* s) {
    Wi* a;
    Wi* b;
    Wi* c;
    Wi* d;
    void* sel;

    a = (Wi*)fn_801E5640(s, 0x81, 0);
    b = (Wi*)fn_801E5640(s, 0x83, 0);
    c = (Wi*)fn_801E5640(s, 0x87, 0);
    d = (Wi*)fn_801E5640(s, 0x86, 0);
    sel = fn_801E7A28(a);
    a->b50 = 1;
    fn_801E5954(s);
    if (sel != fn_801E7A28(a)) {
        sel = fn_801E7A28(a);
    }
    b->a40 = sel;
    *(void**)((u8*)c + 0x50) = sel;
    d->a40 = sel;
    if (!inputBlocked()) {
        u32 btn = lbl_804CB5B8->v48();
        if ((btn & 0x400) && sel != NULL) {
            if (((WV*)a)->v50(sel) == 0) {
                Pt p1 = wpos((WV*)a);
                f32 fx = p1.x; f32 fy = p1.y;
                fn_801E6B64("MH_SUPPORT_NOSUPPORT_NG", s, fx, fy);
            } else {
                mv2(s, a, a->x, -0x24, 1);
                mv2(s, b, -0x34, b->y, 0);
                mv2(s, c, 0x180, c->y, 0);
                mv2(s, d, 0x180, d->y, 0);
                fn_80083B78(s);
                fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            }
        } else if ((btn & 0x2000) && sel != NULL) {
            fn_801E6C44(sel, s, 1);
            s->a40 = 6;
            fn_80083DC4(s, 0xf);
        } else if ((btn & 0x1000) && sel != NULL) {
            fn_801E6D50(sel, s);
            s->a40 = 6;
            fn_80083DC4(s, 0x10);
        } else if (btn & 0x800) {
            fn_80083DC4(s, 0x11);
            fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        }
    }
}

/* Choice of the partner. */
void fn_80215024(Sc* s) {
    Wi* a;
    Wi* w = (Wi*)fn_801E5640(s, 0x84, 0);
    if (w->x != 0x20) mv(s, w, 0x20, w->y, 1);
    FIND(a, 0x82, a48)
    if (a->x != 0x138) mv(s, a, 0x138, a->y, 0);
    a->b50 = 0;
    {
        Wi* t = (Wi*)fn_801E5640(s, 0x80, 0);
        t->a40 = "MESS_SUPPORT_ASK_TGTUNIT";
        fn_801E5734(s, a);
        setHelp(s, "MESS_SUPPORT_HELP01");
    }
}

static inline void mv48(Sc* s) { s16 y2 = s->a48->y; Pt p2; p2.x = 0x18c; p2.y = y2; fn_801E495C(s, s->a48, &p2, 0); }
/* Input in the list of partners. */
void fn_80215148(Sc* s) {
    void* sel;
    Wi* w;
    w = (Wi*)fn_801E5640(s, 0x84, 0);
    s->a48->b50 = 1;
    sel = fn_801E7A28(s->a48);
    fn_801E5954(s);
    if (sel != fn_801E7A28(s->a48)) {
        sel = fn_801E7A28(s->a48);
    }
    if (!inputBlocked()) {
        u32 btn = lbl_804CB5B8->v48();
        if ((btn & 0x400) && sel != NULL) {
            Pt p1 = wpos((WV*)s->a48);
            u8 k;
            f32 fx = p1.x; f32 fy = p1.y;
            if (sel == NULL || ((k = *(u8*)(*(u8**)((u8*)sel + 0xf4) + 8)) != 0 && k != 5)) {
                fn_801E6B64("MH_SUPPORT_NOUNIT_NG", s, fx, fy);
            } else if (((WV*)s->a48)->v50(sel) == 0) {
                fn_801E6B64("MH_SUPPORT_NOREL_NG", s, fx, fy);
            } else {
                mv48(s);
                fn_80083B78(s);
                fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            }
        } else if ((btn & 0x2000) && sel != NULL) {
            fn_801E6C44(sel, s, 1);
            s->a40 = 9;
            fn_80083DC4(s, 0xf);
        } else if ((btn & 0x1000) && sel != NULL) {
            fn_801E6D50(sel, s);
            s->a40 = 9;
            fn_80083DC4(s, 0x10);
        } else if ((btn & 0x800) && fn_801A2224(lbl_8041EB20) == 0) {
            mv2(s, w, -0x34, w->y, 0);
            mv48(s);
            {
                RObj2* r = (RObj2*)s->a48;
                if (r != NULL) {
                    if (--r->rc == 0) { if (r != NULL) r->destroy(1); }
                    s->a48 = NULL;
                }
            }
            fn_80083DC4(s, 5);
            fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        }
    }
}

struct N34 { u8 p[0x34]; f32 z; u32 p38; struct N34* parent; };
f32 fn_801E3468(N34*);
static inline f32 z3(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= fn_801E3468(o->parent); } return v; }
static inline f32 z2(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z3(o->parent); } return v; }
static inline f32 z1(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z2(o->parent); } return v; }
static inline f32 z0(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z1(o->parent); } return v; }

void fn_801E518C(void*, void*, int, f32);
static inline void animTo(void* s, N34* w, f32 v) { if (v != z0(w)) fn_801E518C(s, w, 0, v); }
#define animB(s, a, k) { \
    f32 v3; f32 v2; f32 v1; f32 v0; N34* p; N34* q; N34* r; N34* o; \
    v0 = a->z; p = a->parent; \
    if (p) { v1 = p->z; q = p->parent; if (q) { v2 = q->z; r = q->parent; if (r) { v3 = r->z; o = r->parent; if (o) { v3 *= fn_801E3468(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    if (k != v0) fn_801E518C(s, a, 0, k); \
}
#define animA(s, a, k) { \
    f32 v0; f32 v1; f32 v2; f32 v3; N34* p; N34* q; N34* r; N34* o; \
    v0 = a->z; p = a->parent; \
    if (p) { v1 = p->z; q = p->parent; if (q) { v2 = q->z; r = q->parent; if (r) { v3 = r->z; o = r->parent; if (o) { v3 *= fn_801E3468(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    if (k != v0) fn_801E518C(s, a, 0, k); \
}
extern u8 lbl_803CA870[0x130];
void* fn_8012E390(void*);
extern u32 lbl_804CB728;

/* Answer to the first question. */
void fn_80215828(Sc* s) {
    void* u = fn_801E7A28(s->a44);
    void* v = fn_801E7A28(s->a48);
    Wi* w;
    fn_801E5640(s, 0x84, 0);
    w = (Wi*)fn_801E5640(s, 0x85, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        if ((fn_8012E390(u) == NULL && fn_8012E390(v) == NULL) || fn_8012E3A4(u) == v) {
            fn_80083DC4(s, 0xd);
        } else {
            s->a40 = 0xd;
            fn_80083DC4(s, 0xc);
        }
        break;
    case 0x80:
        if (fn_8012E3A4(u) == v && !(*(u8*)&lbl_804CB728 & 8)) {
            s->a40 = 0xe;
            fn_80083DC4(s, 0xc);
        } else {
            mv2(s, w, 0x18c, w->y, 0);
            fn_80083DC4(s, 8);
        }
        break;
    }
}

void* fn_801E00D0(const char*);
void* fn_800D5448(void*, void*, int);
/* Second question, when a support has to end: the panels fade to half. */
void fn_80215984(Sc* s) {
    N34* a;
    N34* b;
    a = (N34*)fn_801E5640(s, 0x84, 0);
    b = (N34*)fn_801E5640(s, 0x85, 0);
    animA(s, a, 0.5f);
    animTo(s, b, 0.5f);
    {
        u8* m = (u8*)fn_801E00D0("MESS_SUPPORT_ASK_CONFIRM");
        m[0x24] = 1;
        fn_800D5448(m, s, 0);
    }
    setHelp(s, "MESS_COMMON_HELP00");
}

/* Its answer. */
void fn_80215B44(Sc* s) {
    N34* a; N34* b;
    a = (N34*)fn_801E5640(s, 0x84, 0);
    b = (N34*)fn_801E5640(s, 0x85, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        fn_80083DC4(s, (u8)s->a40);
        break;
    case 0x80:
        animA(s, a, 1.0f);
        animTo(s, b, 1.0f);
        fn_80083DC4(s, 0xb);
        break;
    }
}

s8 fn_8012E9B4(void*, void*);
s8 fn_8012E944(void*, void*);
u8 fn_8012E8BC(void*, int);
void fn_8012ED88(void*, int);
void fn_8012EC10(void*, int);
#if TARGET_PC
FE10_PROTO void fn_8012E388(void*, p32arg);
#else
void fn_8012E388(void*, int);
#endif
void fn_8012E398(void*, void*);
void* fn_800D0864(const char*);
#if TARGET_PC
FE10_PROTO void fn_801ABBA8(void*, ptr32<const void>, void*, int);
#else
void fn_801ABBA8(void*, const char*, void*, int);
#endif
#define UNLINK(x, y) if (fn_8012E390(x) != NULL) { void* e = *(void**)((u8*)y + 0xec); if (fn_8012E390(x) != e) { \
    int k = fn_8012E944(x, fn_8012E390(x)); \
    fn_8012ED88(x, k); \
    { void* o = fn_8012E3A4(x); if (o != NULL) { k = fn_8012E944(o, *(void**)((u8*)x + 0xec)); fn_8012ED88(o, k); } } } \
}
#define UNLINK2(x, y) if (fn_8012E390(x) != NULL) { void* e = *(void**)((u8*)y + 0xec); if (fn_8012E390(x) != e) { \
    fn_8012E388(fn_8012E3A4(x), 0); } \
}
/* Makes the two units partners, or raises their level, and says so. */
void fn_80215D04(Sc* s) {
    N34* a; N34* b; void* u; void* v;
    u = fn_801E7A28(s->a44);
    v = fn_801E7A28(s->a48);
    a = (N34*)fn_801E5640(s, 0x84, 0);
    b = (N34*)fn_801E5640(s, 0x85, 0);
    animA(s, a, 0.5f);
    animTo(s, b, 0.5f);
    UNLINK(u, v)
    UNLINK(v, u)
    UNLINK2(u, v)
    UNLINK2(v, u)
    fn_8012E398(u, v);
    fn_8012E398(v, u);
    {
        s8 a1 = fn_8012E9B4(u, v);
        s8 b1 = fn_8012E9B4(v, u);
        fn_8012EC10(u, a1);
        fn_8012EC10(v, b1);
        switch (fn_8012E8BC(u, a1)) {
        case 1:
            fn_801ABBA8(fn_800D0864("MESS_SUPPORT_LV_C"), "SFX_FF_ITEM_GET1", s, 2);
            break;
        case 2:
            fn_801ABBA8(fn_800D0864("MESS_SUPPORT_LV_B"), "SFX_FF_ITEM_GET1", s, 2);
            break;
        case 3:
            fn_801ABBA8(fn_800D0864("MESS_SUPPORT_LV_A"), "SFX_FF_ITEM_GET1", s, 2);
            break;
        }
    }
}

/* After the message: back to the choice of the partner. */
void fn_802160C0(Sc* s) {
    N34* a = (N34*)fn_801E5640(s, 0x84, 0);
    Wi* b = (Wi*)fn_801E5640(s, 0x85, 0);
    animB(s, a, 1.0f);
    mv2(s, b, 0x18c, b->y, 0);
    fn_80083DC4(s, 8);
}

/* Ends the support of both units and says so. */
void fn_802161FC(Sc* s) {
    void* e; N34* a; void* u; void* v; N34* b;
    u = fn_801E7A28(s->a44);
    v = fn_801E7A28(s->a48);
    a = (N34*)fn_801E5640(s, 0x84, 0);
    b = (N34*)fn_801E5640(s, 0x85, 0);
    animA(s, a, 0.5f);
    animTo(s, b, 0.5f);
    if (fn_8012E390(u) != NULL) {
        int k = fn_8012E944(u, fn_8012E390(u));
        fn_8012ED88(u, k);
    }
    if (fn_8012E390(v) != NULL) {
        int k = fn_8012E944(v, fn_8012E390(v));
        fn_8012ED88(v, k);
    }
    if (fn_8012E390(u) != NULL) {
        fn_8012E388(fn_8012E3A4(u), 0);
    }
    if (fn_8012E390(v) != NULL) {
        e = *(void**)((u8*)u + 0xec);
        if (fn_8012E390(v) != e) {
            fn_8012E388(fn_8012E3A4(v), 0);
        }
    }
    fn_8012E388(u, 0);
    fn_8012E388(v, 0);
    fn_801ABBA8(fn_800D0864("MESS_SUPPORT_LV_N"), "SFX_FF_ITEM_LOST1", s, 2);
}

void fn_80216478(Sc* s) {
    N34* a = (N34*)fn_801E5640(s, 0x84, 0);
    Wi* b = (Wi*)fn_801E5640(s, 0x85, 0);
    animB(s, a, 1.0f);
    mv2(s, b, 0x18c, b->y, 0);
    fn_80083DC4(s, 8);
}

extern char lbl_803CAB38[];
u8* fn_80060728(void*);
#if TARGET_PC
FE10_PROTO void fn_801E7938(void*, p32arg);
#else
void fn_801E7938(void*, int);
#endif
/* Back from the unit's info page (fn_801E6C44) or from the list of units (fn_801E6D50): selects the unit it showed last in
   the list the player came from. */
#define HLP(name, off) \
void name(Sc* s) { \
    switch (s->a40) { \
    case 6: { void* w = fn_801E5640(s, 0x81, 0); if (w != NULL) fn_801E7938(w, *(int*)(fn_80060728(lbl_803CAB38) + off)); break; } \
    case 9: { void* w = fn_801E5640(s, 0x82, 0); if (w != NULL) fn_801E7938(w, *(int*)(fn_80060728(lbl_803CAB38) + off)); break; } \
    } \
    fn_80083DC4(s, (u8)s->a40); \
}
HLP(fn_802165B4, 0x24)
HLP(fn_8021667C, 0x28)

#if TARGET_PC
FE10_PROTO void* fn_80081050(void*, p32arg);
#else
void* fn_80081050(void*, int);
#endif
#if TARGET_PC
FE10_PROTO void* fn_80081194(void*, p32arg);
#else
void* fn_80081194(void*, int);
#endif
void fn_801E4094(void*);
extern void* lbl_8038F5C8[];
struct P58 { u8 p[0x40]; int a, b, c, d, e, f; };
/* Starts the screen. */
P58* fn_80216744(int x) {
    P58* o;
    if (x != 0) {
        o = (P58*)fn_80081194(lbl_8038F5C8, x);
    } else {
        o = (P58*)fn_80081050(lbl_8038F5C8, x);
    }
    if (o != NULL) {
        fn_801E4094(o);
        o->a = 0; o->b = 0; o->c = 0; o->d = 0; o->e = 0; o->f = 0;
    }
    return o;
}
}
