/* Steps of the forge shop process (script lbl_803905A0, fn_8022DFE0.cpp): the lists, the coin, the cards, the name and
   the unit that gets the weapon. (From fn_80225DB4.cpp, which feeds other link units too.) */
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/forge_shop.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E5734(void*, void*);
void fn_801E518C(void*, void*, int, f32);
void fn_801E4D1C(void*, void*, int);
void fn_801E495C(void*, void*, void*, int);
void fn_801E41E4(void*, void*, void*, int);
void fn_801E4F50(void*, void*, int);
f32 fn_801E33B4(void*);
f32 fn_801E3468(void*);
void fn_801EA538(void*, void*);
void fn_801E5954(void*);
void fn_80083B78(void*);
void fn_80083DC4(void*, int);
void* fn_8014C2AC(void*);
void fn_80253EE4(const char*, f32);
extern VO0N* lbl_804CB5B8;
extern u8 lbl_803CAB38[];
struct XY { s16 x, y; };
class MV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); };
struct Wy { void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; void* a54; u8 p58[8]; u8 a60; u8 p61[7]; u8 a68; u8 p69[0x13]; void* a7c; int a80; };
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
static inline void mv2(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E41E4(s, w, &p, f); }
static inline void mv3(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E495C(s, w, &p, f); }
static inline XY mk(u32 r) { XY q; q.x = r >> 16; q.y = r; return q; }
struct HH { u8 p[0x64]; const char* a64; };
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
static inline void sound(const char* name) { fn_80253EE4(name, 0.0f); }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)fn_801E5640(s, id_, 0); if (v == NULL) { v = s->fld; fn_801E5448(s, v); }

/* ---- fn_8022E2D0: the list of weapon kinds and the price window; welcome */
void* fn_802167C8(void*, int, int, int, int, int, int);
extern u8 lbl_8038FA38[], lbl_8038E160[];
void fn_8014BED4(void*, void*);
void* fn_800D4188(const char*, void*);
void fn_800D3BCC(void*, int);
class FP { public: virtual int v08(); virtual int v0C(); virtual void* v10(int, int); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(void*); virtual int v2C(); virtual int v30(int); virtual int v34(); virtual int v38(int); };
struct W74 { void* vt; u8 p[0x6c]; int a70; };
struct WH { WF w; int a40; int a44; };
struct S27 { u8 p[0x68]; W74* a68; u8 p6c[0xc]; WH* a78; u8 p7c[0xc]; struct { void* a0; u8 p4[0x9c]; const char* aa0; }* a88; void* a8c; };
static inline W74* newW74(void) {
    W74* o = (W74*)fn_80079150(0x74);
    if (o != NULL) {
        fn_802167C8(o, 0xe0, 0x66, 0x158, 0xda, 0x226, 0);
        o->vt = lbl_8038FA38;
        o->a70 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline WH* newWH(void) {
    WH* o = (WH*)fn_80079150(0x48);
    if (o != NULL) {
        wfInit(&o->w, 0x14e, 0x149, 0x236, 0x173, 0xe8, 0x2a, 0x226, 0x10);
        o->w.vt = lbl_8038E160;
        o->a40 = 0;
        o->a44 = -1;
        ((VO0N*)o)->v2C();
    }
    return o;
}
void fn_8022E2D0(S27* s) {
    {
        W74* r = newW74();
        s->a68 = r;
        if (r != NULL) ((WF*)r)->rc++;
    }
    ((WF*)s->a68)->id = 0;
    ((WF*)s->a68)->a28 = 8;
    ((FP*)s->a68)->v38(0);
    fn_801E5448(s, s->a68);
    {
        WH* r = newWH();
        s->a78 = r;
        if (r != NULL) r->w.rc++;
    }
    s->a78->w.id = 4;
    s->a78->w.a28 = 8;
    fn_801E5448(s, s->a78);
    fn_8014BED4(s->a88->a0, s);
    s->a8c = fn_800D4188("RID_BASE_SHOP_TALK_CHIP", s);
    fn_800D3BCC(s->a8c, 0xc);
    { void* t = s; const char* h = s->a88->aa0; setHelpR(t, h); }
}

/* ---- fn_8022EBB8, fn_8022F1A8: input on the list of kinds and on the list of weapons */
int fn_802172F8(void*);
int fn_801A2224(void*);
#if TARGET_PC
FE10_PROTO void fn_801A1DCC(void*, p32arg, f32, f32);
FE10_PROTO void fn_801A1AC4(void*, void*, p32arg, f32, f32);
#else
void fn_801A1DCC(void*, int, f32, f32);
void fn_801A1AC4(void*, void*, int, f32, f32);
#endif
void fn_801A1CFC(void*);
void fn_801A1F64(void*, void*, f32, f32);
void fn_801A1BE0(void*, void*, void*, f32, f32);
struct Ms { u32 fl; u8 p[0x100]; };
extern Ms lbl_8041EB20;
class LV { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); virtual int v34(void*); virtual int v38(int); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual u32 v4C(); virtual int v50(void*); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(int); };
struct S13 { u8 p[0x40]; u32 a40; u8 p44[0x28]; LV* a6c; u8 p70[0x11]; u8 a81; f32 a84; struct { u8 p[0xc]; void* ac; u8 p10[0x40]; void* a50; u8 p54[0xc]; void* a60; u8 p64[0x38]; const char* a9c; u8 pa0[4]; const char* aa4; }* a88; };
struct WB4 { u8 p[0x44]; int a44; };
static inline void shA(LV* a) {
    XY c = mk(a->v4C());
    int v = a->v48();
    f32 x = c.x; f32 y = c.y;
    fn_801A1DCC(&lbl_8041EB20, v, x, y);
}
static inline void shB(void* s, LV* a) {
    XY c = mk(a->v4C());
    int v = a->v48();
    f32 x = c.x; f32 y = c.y;
    fn_801A1AC4(&lbl_8041EB20, s, v, x, y);
    lbl_8041EB20.fl |= 2;
}
void fn_8022EBB8(S13* s) {
    LV* a;
    int cur;
    int k;
    WB4* b;
    a = (LV*)fn_801E5640(s, 0, 0);
    b = (WB4*)fn_801E5640(s, 4, 0);
    cur = fn_802172F8(a);
    a->v38(1);
    fn_801E5954(s);
    if (cur != fn_802172F8(a)) {
        cur = fn_802172F8(a);
        if (fn_801A2224(&lbl_8041EB20) != 0) shA(a);
    }
    b->a44 = -1;
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && fn_801A2224(&lbl_8041EB20) == 0) {
        if (a->v60(cur) == 0) {
            sound("SFX_SYS_MISS1");
            fn_8014C2AC(s->a88->a50);
            { void* t = s; const char* h = s->a88->a9c; setHelpR(t, h); }
            s->a81 = 5;
            fn_80083DC4(s, 0x27);
        } else {
            fn_80083B78(s);
            sound("SFX_SYS_SELECT1");
        }
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        shB(s, a);
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        a->v38(0);
        fn_80083DC4(s, 0x31);
        sound("SFX_SYS_CANCEL1");
    }
}
#if TARGET_PC
FE10_PROTO p32ret fn_80217ABC(void*);
FE10_PROTO void fn_80110BB4(void*, p32arg);
#else
u32 fn_80217ABC(void*);
void fn_80110BB4(void*, u32);
#endif
int fn_80111074(void*);
int fn_800626E0(void*);
void fn_8022E7A0(void*);
struct C0 { void* vt; int rc; };
static inline void setUnit(S13* s, u32 v) {
    if (s->a40 != v) fn_80110BB4(&s->a40, v);
}
#if TARGET_PC
/* Host: clang requires C++ linkage for templates (the file is inside extern "C") */
extern "C++" {
template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
}
#else
template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
#endif
void fn_8022F1A8(S13* s) {
    WB4* b;
    u32 cur;
    int k;
    b = (WB4*)fn_801E5640(s, 4, 0);
    cur = fn_80217ABC(s->a6c);
    s->a6c->v38(1);
    fn_801E5954(s);
    if (cur != fn_80217ABC(s->a6c)) {
        setUnit(s, fn_80217ABC(s->a6c));
        if (fn_801A2224(&lbl_8041EB20) != 0) {
            XY c = mk(s->a6c->v4C());
            f32 x = c.x; f32 y = c.y;
            fn_801A1F64(&lbl_8041EB20, &s->a40, x, y);
        }
    } else {
        setUnit(s, cur);
    }
    b->a44 = (f32)fn_80111074(&s->a40) * s->a84;
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && fn_801A2224(&lbl_8041EB20) == 0) {
        int need = b->a44;
        if (need > fn_800626E0(lbl_803CAB38)) {
            sound("SFX_SYS_MISS1");
            fn_8014C2AC(s->a88->a60);
            { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
            fn_80083DC4(s, 0x29);
        } else {
            sound("SFX_SYS_SELECT1");
            fn_80083B78(s);
        }
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        XY c = mk(s->a6c->v4C());
        f32 x = c.x; f32 y = c.y;
        fn_801A1BE0(&lbl_8041EB20, s, &s->a40, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        mvR(s, s->a6c, 0x134);
        {
            LV* p = s->a6c;
            if (p) {
                if (--((C0*)p)->rc == 0 && p) p->v08(1);
                s->a6c = 0;
            }
        }
        fn_8022E7A0(s);
        fn_8014C2AC(s->a88->ac);
        fn_80083DC4(s, 6);
        sound("SFX_SYS_CANCEL1");
    }
}

/* ---- fn_80230A34: the weapon and the coin side by side; asks for the coin again after a cancel (the first time it is
   fn_802307F4) */
void fn_8021A434(void*, void*);
void fn_800D0B38(int, void*);
void* fn_8024BC94(void);
const char* fn_8010F5E0(void*);
#if TARGET_PC
FE10_PROTO p32ret fn_8010F64C(void*, int);
#else
int fn_8010F64C(void*, int);
#endif
void fn_80290DDC(char*, const char*, ...);
extern u8 lbl_8038F8D0[], lbl_8038F898[], lbl_8038F7F0[];
struct WP { void* vt; u8 p[0x70]; u8 a74; u8 p75[0x13]; int a88; };
struct WN { WF w; s8 a40; int a44; u8 a48; };
struct Un { u8 p[0x16]; u16 a16; };
struct S9 { u8 p[0x70]; struct { u8 p[0x70]; void* a70; }* a70; Wy* a74; u8 p78[0x10]; struct { u8 p[0x24]; void* a24; void* a28; u8 p2c[0xc]; void* a38; void* a3c; u8 p40[0x64]; const char* aa4; }* a88; };
static inline WP* newP(void) {
    WP* o = (WP*)fn_80079150(0x8c);
    if (o != NULL) {
        fn_802167C8(o, 0x198, 0x66, 0x104, 0xda, 0x1e0, 1);
        o->vt = lbl_8038F8D0;
        o->a74 = 0;
        o->a88 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline WN* newN(void) {
    WN* o = (WN*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x19d, 0x13c, 0x293, 0x19c, 0xf6, 0x60, 0x1c2, 0x10);
        o->w.vt = lbl_8038F898;
        o->a40 = -1;
        o->a44 = coinItem();
        o->a48 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline void fmtUnit(char* buf, WN* w) {
    switch (*((s8*)fn_8024BC94() + 0x1bc8)) {
    case 0: {
        Un* u = (Un*)w->a44;
        int id = u->a16;
        fn_80290DDC(buf, "#P%03x#C%02x%s#c", id + 0x80, 0x22, fn_8010F5E0(u));
        break;
    }
    case 1: {
        int k;
        const char* n;
        Un* u = (Un*)w->a44;
        n = fn_8010F5E0(u);
        k = fn_8010F64C(u, 0);
        fn_80290DDC(buf, "%s#C%02x%s#c#P%03x", k, 0x22, n, u->a16 + 0x80);
        break;
    }
    default: {
        Un* u = (Un*)w->a44;
        int id = u->a16;
        fn_80290DDC(buf, "#P%03x#C%02x%s#c", id + 0x80, 0x22, fn_8010F5E0(u));
        break;
    }
    }
}
void fn_80230A34(S9* s) {
    Wy* a;
    WN* n;
    f32 v3, v2, v1, v0;
    char buf[0x40];
    FIND(a, 5, a74)
    CHAIN(a, a30, fn_801E33B4, v0, v1, v2, v3)
    if (1.0f != v0) fn_801E4D1C(s, a, 0);
    a = (Wy*)fn_801E5640(s, 3, 0);
    if (a == NULL) {
        WP* o = newP();
        a = (Wy*)o;
        *(s16*)((u8*)o + 8) = 3;
        *(s16*)((u8*)o + 0x28) = 8;
        fn_8021A434(o, s->a70->a70);
        fn_801E5448(s, o);
    }
    if (a->x != 0x144) mv(s, a, 0x144, a->y, 0);
    n = (WN*)fn_801E5640(s, 0xb, 0);
    if (n == NULL) {
        n = newN();
        n->w.id = 0xb;
        n->w.a28 = 8;
        n->a40 = 1;
        fn_801E5448(s, n);
    }
    if (n->w.x0 != 0x149) mv(s, (Wy*)n, 0x149, n->w.y0, 0);
    fmtUnit(buf, n);
    fn_800D0B38(0, buf);
    fn_8014C2AC(s->a88->a28);
}

/* ---- fn_802313D0, fn_802315E8: the five cards and the choice of one */
void fn_800D3C30(void*, int);
void* fn_80081194(void*, void*);
void* fn_80081050(void*, void*);
extern u8 lbl_8038F828[], lbl_80390A38[];
struct WR { WF w; int a40; LN l44; int a4c, a50, a54, a58, a5c; u8 a60; s8 a61; u8 p62[6]; u8 a68; u8 p69; s16 a6a, a6c, a6e; };
struct PR { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33[5]; void* a38; };
struct S11 { u8 p[0x88]; struct { u8 p[0x30]; void* a30; u8 p34[0x60]; const char* a94; }* a88; void* a8c; };
static inline WR* newR(void) {
    WR* o = (WR*)fn_80079150(0x70);
    if (o != NULL) {
        gInit((G40*)o, 4, 0x74, 0x25c, 0x12a, 0x258, 0xb6, 0x244, 0x10);
        o->w.vt = lbl_8038F828;
        o->a60 = 0;
        o->a61 = -1;
        o->a68 = 0;
        o->a6a = 0;
        o->a6c = -0x8000;
        o->a6e = -0x8000;
        o->a4c = 0; o->a50 = 0; o->a54 = 0; o->a58 = 0; o->a5c = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
void fn_802313D0(S11* s) {
    WR* o;
    fn_800D3C30(s->a8c, 0xc);
    fn_801E4F50(s, fn_801E5640(s, 5, 0), 0);
    o = newR();
    o->w.id = 0xc;
    o->w.a28 = 8;
    o->a68 = 0;
    o->a60 = 0;
    fn_801E5448(s, o);
    fn_8014C2AC(s->a88->a30);
    { void* t = s; const char* h = s->a88->a94; setHelpR(t, h); }
    fn_801E5734(s, o);
    {
        PR* p = (PR*)fn_80081194(lbl_80390A38, s);
        p->a30 = 0;
        p->a31 = 0;
        p->a32 = -1;
        p->a38 = o;
        if (p->a31 == -1) p->a31 = p->a32;
    }
}
struct PR2 { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33; void* a34; void* a38; };
struct WR2 { void* vt; u8 p4[0x48]; int a4c[5]; u8 a60; u8 p61[7]; u8 a68; u8 p69; s16 a6a; };
struct S23 { u8 p[0x8c]; void* a8c; };
static inline int rSel(WR2* a) { return a->a4c[a->a6a]; }
class FO2 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual u32 v34(); };
void fn_802315E8(S23* s) {
    WR2* a;
    u32 cur;
    int k;
    a = (WR2*)fn_801E5640(s, 0xc, 0);
    a->a68 = 1;
    a->a60 = 1;
    cur = rSel(a);
    fn_801E5954(s);
    if (cur != rSel(a)) {
        if (fn_801A2224(&lbl_8041EB20) != 0) {
            XY q = mk(((FO2*)a)->v34());
            int v = ((FO2*)a)->v30();
            f32 x = q.x; f32 y = q.y;
            fn_801A1DCC(&lbl_8041EB20, v, x, y);
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && fn_801A2224(&lbl_8041EB20) == 0) {
        sound("SFX_SYS_SELECT1");
        fn_80083B78(s);
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        XY q = mk(((FO2*)a)->v34());
        int v = ((FO2*)a)->v30();
        f32 x = q.x; f32 y = q.y;
        fn_801A1AC4(&lbl_8041EB20, s, v, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        a->a68 = 0;
        {
            PR2* p = (PR2*)fn_80081050(lbl_80390A38, s);
            p->a30 = 1;
            p->a31 = 0;
            p->a32 = -1;
            p->a34 = s;
            p->a38 = a;
            if (p->a31 == -1) p->a31++;
        }
        fn_800D3BCC(s->a8c, 0xc);
        fn_80083DC4(s, 0x13);
        sound("SFX_SYS_CANCEL1");
    }
}

/* ---- fn_80231DC0: the chosen card, large, next to the weapon and the coin */
void fn_8021CCF0(void*, int);
void* fn_8021CD4C(void*);
struct C4 { s8 r, g, b, a; };
#if TARGET_PC
FE10_PROTO ptr32<C4> fn_8021CD58(void*);
#else
C4* fn_8021CD58(void*);
#endif
struct S10 { u8 p[0x70]; struct { u8 p[0x70]; void* a70; }* a70; u8 p74[0x14]; struct { u8 p[0x38]; void* a38; void* a3c; u8 p40[0x64]; const char* aa4; }* a88; };
struct WO { WF w; s8 a40; u8 p41[3]; void* a44; };
static inline WO* newO(void) {
    WO* o = (WO*)fn_80079150(0x48);
    if (o != NULL) {
        wfInit(&o->w, -0x2c, 0x50, 0xcc, 0x190, 0xf8, 0x140, 0x226, 0x10);
        o->w.vt = lbl_8038F7F0;
        o->a40 = -1;
        o->a44 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
void fn_80231DC0(S10* s) {
    Wy* a;
    Wy* b;
    Wy* c;
    a = (Wy*)fn_801E5640(s, 0xd, 0);
    if (a->x != 0x68) mv2(s, a, 0x68, 0x74, 1);
    b = (Wy*)fn_801E5640(s, 0xe, 0);
    if (b == NULL) {
        WO* o = newO();
        b = (Wy*)o;
        o->w.id = 0xe;
        o->w.a28 = 8;
        fn_8021CCF0(o, (s8)*((u8*)a + 0x40));
        fn_801E5448(s, o);
    }
    if (b->x != 0x28) mv(s, b, 0x28, b->y, 0);
    c = (Wy*)fn_801E5640(s, 3, 0);
    if (c == NULL) {
        WP* o = newP();
        c = (Wy*)o;
        *(s16*)((u8*)o + 8) = 3;
        *(s16*)((u8*)o + 0x28) = 8;
        fn_8021A434(o, s->a70->a70);
        fn_801E5448(s, o);
    }
    if (c->x != 0x144) mv(s, c, 0x144, c->y, 0);
    a = (Wy*)fn_801E5640(s, 0xb, 0);
    if (a == NULL) {
        WN* n = newN();
        a = (Wy*)n;
        n->w.id = 0xb;
        n->w.a28 = 8;
        n->a40 = -1;
        fn_801E5448(s, n);
    }
    if (a->x != 0x149) mv(s, a, 0x149, a->y, 0);
    {
        C4 k = *fn_8021CD58(b);
        fn_800D0B38(0, fn_8021CD4C(b));
        if (k.r != 0 || k.g != 0 || k.b != 0 || k.a != 0) {
            fn_8014C2AC(s->a88->a38);
            { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
        } else {
            fn_8014C2AC(s->a88->a3c);
            fn_80083DC4(s, 0x1b);
        }
    }
}

/* ---- fn_802326F0, fn_802327A4: name entry */
#if TARGET_PC
FE10_PROTO char * fn_80110F08(void*);
#else
u32 fn_80110F08(void*);
#endif
void fn_8022DE0C(void*, const char*, int, void*);
struct S28 { u8 p[0x70]; struct { u8 p[0x70]; void** a70; }* a70; u8 p74[0x14]; struct { u8 p[0x40]; void* a40; void* a44; u8 p48[0x68]; const char* ab0; }* a88; };
static inline void pick(S28* s) {
    u16 id;
    void** u;
    const char* n;
    Un* r;
    u = s->a70->a70;
    r = (Un*)u[0];
    if (r != NULL) id = r->a16; else id = 0;
    n = fn_8010F5E0(r);
    fn_8022DE0C((void*)fn_80110F08(u), n, (u8)id + 0x81, s);
}
void fn_802326F0(S28* s) {
    pick(s);
    fn_8014C2AC(s->a88->a44);
    { void* t = s; const char* h = s->a88->ab0; setHelpR(t, h); }
}
void fn_802327A4(S28* s) {
    pick(s);
    fn_8014C2AC(s->a88->a40);
    { void* t = s; const char* h = s->a88->ab0; setHelpR(t, h); }
}

/* ---- fn_80233000 and on: the unit list, who gets the weapon */
#if TARGET_PC
FE10_PROTO void fn_80232864(void* p, ptr32<const void>);
#else
void fn_80232864(void* p, void* arg);
#endif
struct S3 { u8 p[0x7c]; Wy* a7c; u8 p80[8]; struct { u8 p[0x48]; void* a48; u8 p4c[0x44]; const char* a90; }* a88; };
void fn_80233000(S3* s) {
    Wy* a;
    Wy* b;
    f32 w0, w1, w2, w3;
    f32 v3, v2, v1, v0;
    FIND(a, 0xa, a7c)
    CHAIN(a, a30, fn_801E33B4, v3, v2, v1, v0)
    if (1.0f != v3) fn_801E4D1C(s, a, 0);
    a = (Wy*)fn_801E5640(s, 6, 0);
    a->a50 = 1;
    if (a->y != 0x1c) mv(s, a, a->x, 0x1c, 1);
    a->a51 = 0;
    a->a7c = fn_80232864;
    a->a80 = 1;
    CHAIN(a, a34, fn_801E3468, w0, w1, w2, w3)
    if (1.0f != w0) fn_801E518C(s, a, 0, 1.0f);
    b = (Wy*)fn_801E5640(s, 7, 0);
    if (b->x != 0x20) mv(s, b, 0x20, b->y, 0);
    ((MV*)b)->v34(fn_801E7A28(a));
    b->a4c = 0;
    b->a68 = 0;
    b->a4e = 1;
    {
        Wy* w = (Wy*)fn_801E5640(s, 9, 0);
        if (w != NULL && w->x != 0x150) mv(s, w, 0x150, w->y, 0);
    }
    {
        Wy* w = (Wy*)fn_801E5640(s, 8, 0);
        if (w->x != 0x12a) mv(s, w, 0x12a, w->y, 0);
    }
    fn_801E5734(s, a);
    fn_8014C2AC(s->a88->a48);
    { void* t = s; s = (S3*)s->a88->a90; setHelpR(t, (const char*)s); }
}
int fn_80060754(void*);
int* fn_801059B0(void);
int fn_80105158(int*);
#if TARGET_PC
FE10_PROTO void fn_801E6C44(void*, void*, p32arg);
#else
void fn_801E6C44(void*, void*, int);
#endif
void fn_801E6D50(void*, void*);
class TW { public: virtual int v08(int); virtual int v0C(int); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*); };
struct RC { void* vt; int rc; };
struct S8 { u8 p[0x81]; u8 a81; u8 p82[6]; struct { u8 p[0x68]; void* a68; u8 p6c[0x10]; void* a7c; u8 p80[0x24]; const char* aa4; }* a88; };
static inline void rel(RC* p) {
    if (p != NULL) {
        if (--p->rc == 0 && p != NULL) ((TW*)p)->v08(1);
    }
}
void fn_80233324(S8* s) {
    Wy* a;
    RC* b;
    Wy* c;
    Wy* d;
    Wy* e;
    void* f;
    int k;
    a = (Wy*)fn_801E5640(s, 6, 0);
    b = (RC*)fn_801E5640(s, 0xa, 0);
    c = (Wy*)fn_801E5640(s, 7, 0);
    d = (Wy*)fn_801E5640(s, 9, 0);
    e = (Wy*)fn_801E5640(s, 8, 0);
    f = fn_801E7A28(a);
    fn_801E5954(s);
    if (f != fn_801E7A28(a)) {
        f = fn_801E7A28(a);
        ((TW*)c)->v34(f);
        fn_801EA538(e, f);
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && f != NULL) {
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
        if (((TW*)a)->v50(f) == 0) {
            fn_8014C2AC(s->a88->a68);
            { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
            fn_80083DC4(s, 0x2b);
        } else {
            fn_80083DC4(s, 0x25);
        }
        return;
    }
    if ((k & 0x4000) && fn_80060754(lbl_803CAB38) != 0) {
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
        {
            int* m = fn_801059B0();
            if (*m - fn_80105158(m) < 1) {
                fn_8014C2AC(s->a88->a7c);
                { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
                fn_80083DC4(s, 0x2e);
            } else {
                fn_80083DC4(s, 0x26);
            }
        }
        return;
    }
    if ((k & 0x2000) && f != NULL) {
        fn_801E6C44(f, s, 1);
        s->a81 = 0x23;
        fn_80083DC4(s, 0x2f);
    } else if ((k & 0x1000) && f != NULL) {
        fn_801E6D50(f, s);
        s->a81 = 0x23;
        fn_80083DC4(s, 0x30);
    } else if (k & 0x800) {
        mv3(s, a, a->x, -0x24, 0);
        mv3(s, c, -0x34, c->y, 0);
        if (d != NULL) mv3(s, d, 0x1a4, d->y, 0);
        mv3(s, e, 0x17e, e->y, 0);
        fn_801E4F50(s, b, 0);
        rel(b);
        fn_80083DC4(s, 0x1e);
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
    }
}
struct S6 { u8 p[0x88]; struct { u8 p[0x4c]; void* a4c; u8 p50[0x28]; void* a78; }* a88; };
struct W7 { u8 p[0x4e]; u8 a4e; u8 p4f[0x19]; u8 a68; };
void fn_802336E8(S6* s) {
    f32 v3, v2, v1, v0;
    Wy* a = (Wy*)fn_801E5640(s, 6, 0);
    CHAIN(a, a34, fn_801E3468, v0, v1, v2, v3)
    if (0.5f != v0) fn_801E518C(s, a, 1, 0.5f);
    {
        W7* w = (W7*)fn_801E5640(s, 7, 0);
        w->a68 = 1;
        w->a4e = 0;
    }
    fn_801E4F50(s, fn_801E5640(s, 0xa, 0), 0);
    fn_8014C2AC(s->a88->a4c);
}
void fn_80233944(S6* s) {
    f32 v3, v2, v1, v0;
    Wy* a = (Wy*)fn_801E5640(s, 6, 0);
    CHAIN(a, a34, fn_801E3468, v0, v1, v2, v3)
    if (0.5f != v0) fn_801E518C(s, a, 1, 0.5f);
    {
        W7* w = (W7*)fn_801E5640(s, 7, 0);
        w->a68 = 0;
    }
    fn_801E4F50(s, fn_801E5640(s, 0xa, 0), 0);
    fn_8014C2AC(s->a88->a78);
}
}
