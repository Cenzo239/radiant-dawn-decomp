#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E5734(void*, void*);
void fn_801E518C(void*, void*, int, f32);
void fn_801E4D1C(void*, void*, int);
void fn_801E495C(void*, void*, void*, int);
f32 fn_801E33B4(void*);
f32 fn_801E3468(void*);
void fn_801EA538(void*, void*);
void fn_80083B78(void*);
void fn_80083DC4(void*, int);
void* fn_8010B22C(int);
int fn_8011B8A4(void*);
void* fn_8014C2AC(void*);
extern u8 lbl_803CA870[0x130];
extern u8 lbl_8038FB98[];
#if TARGET_PC
FE10_PROTO void fn_80232864(void* p, ptr32<const void>);
#else
void fn_80232864(void* p, void* arg);
#endif
struct XY { s16 x, y; };
class MV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); };
struct Wy { void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; void* a54; u8 p58[8]; u8 a60; u8 p61[7]; u8 a68; u8 p69[0x13]; void* a7c; int a80; };
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
static inline void mv3(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E495C(s, w, &p, f); }
struct HH { u8 p[0x64]; const char* a64; };
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)fn_801E5640(s, id_, 0); if (v == NULL) { v = s->fld; fn_801E5448(s, v); }
struct WU { WF w; f32 a40; void* a44; void* a48; };
static inline WU* newU(void) {
    WU* o = (WU*)fn_80079150(0x4c);
    if (o != NULL) {
        wfInit(&o->w, 0x191, 0x45, 0x297, 0x13b, 0x106, 0xf6, 0x1b8, 0x10);
        o->w.vt = lbl_8038FB98;
        o->a40 = -1.0f;
        o->a44 = 0;
        o->a48 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline void newUnit(void* s, void* u) {
    WU* o = newU();
    o->w.id = 0x86;
    o->w.a28 = 8;
    {
        void* g = *(void**)lbl_803CA870;
        f32 f;
        o->a44 = g;
        f = g != NULL ? (f32)fn_8011B8A4((u8*)g + 0x12c) : -1.0f;
        o->a40 = f;
    }
    o->a48 = u;
    fn_801E5448(s, o);
    mv(s, (Wy*)o, 0x13d, o->w.y0, 1);
}
void fn_80227528(void* s) {
    u8* g = lbl_803CA870;
    void* u = fn_8010B22C(*(int*)(g + 0x18));
    Wy* a = (Wy*)fn_801E5640(s, 0x83, 0);
    Wy* b = (Wy*)fn_801E5640(s, 0x87, 0);
    mv3(s, b, 0x191, b->y, 0);
    switch (g[0xc]) {
    case 0x81:
        mv3(s, a, 0x1a4, a->y, 0);
        newUnit(s, u);
        fn_80083B78(s);
        break;
    case 0x80:
        fn_80083DC4(s, 8);
        break;
    }
}

void fn_801E41E4(void*, void*, void*, int);
static inline void mv2(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E41E4(s, w, &p, f); }
s16 fn_802225E8(void*, int);
void** fn_8022291C(void*);
extern u8 lbl_8038FBD0[];
struct WQ { WF w; void* a40; };
struct S5 { u8 p[0x48]; Wy* a48; u8 p4c[0xc]; Wy* a58; };
static inline WQ* newQ(void) {
    WQ* o = (WQ*)fn_80079150(0x4c);
    if (o != NULL) {
        wfInit(&o->w, 0x191, 0x45, 0x297, 0x10b, 0x106, 0xc6, 0x1cc, 0x10);
        o->w.vt = lbl_8038FBD0;
        o->a40 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
struct LS { u8 p[0x4c]; u8 a4c; u8 p4d[3]; s16 a50; };
static inline s16 clampPos(s16 v) { return v < 0 ? 0 : v; }
void fn_801E4F50(void*, void*, int);

void fn_801E5954(void*);
void fn_80253EE4(const char*, f32);
extern VO0N* lbl_804CB5B8;
extern u8 lbl_803CAB38[];
int fn_80060754(void*);
int* fn_801059B0(void);
int fn_80105158(int*);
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
void* fn_8011A158(void*);
extern u8 lbl_8038FB60[];
struct WQ2 { WF w; void* a40; };
static inline WQ* newQ2(void) { return newQ(); }
static inline WQ2* newV(void) {
    WQ2* o = (WQ2*)fn_80079150(0x44);
    if (o != NULL) {
        wfInit(&o->w, 0x198, 0x13c, 0x28e, 0x19c, 0xf6, 0x60, 0x1e0, 0x10);
        o->w.vt = lbl_8038FB60;
        o->a40 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
struct S12 { u8 p[0x58]; WQ2* a58; };
void fn_80227B2C(S12* s) {
    void* cur;
    Wy* w;
    w = (Wy*)fn_801E5640(s, 0x81, 0);
    if (w != NULL && w->y != -0x24) mv3(s, w, w->x, -0x24, 0);
    w = (Wy*)fn_801E5640(s, 0x82, 0);
    if (fn_8022291C(w) != NULL) cur = *fn_8022291C(w);
    else cur = NULL;
    {
        WQ* q = newQ();
        q->w.id = 0x87;
        q->w.a28 = 8;
        q->a40 = cur;
        fn_801E5448(s, q);
    }
    {
        WQ2* r = newV();
        s->a58 = r;
        if (r != NULL) r->w.rc++;
    }
    s->a58->w.id = 0x88;
    s->a58->w.a28 = 8;
    s->a58->a40 = cur != NULL ? fn_8011A158(cur) : NULL;
    fn_801E5448(s, s->a58);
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
struct C0 { void* vt; int rc; };
class LI { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); };
extern u8 lbl_8038CE68[], lbl_8038CE30[];
void fn_8021FEC8(void* p);
struct K58 { WF w; void* a40; u8 a44; u8 a45[8]; };
struct K50 { WF w; void* a40; u8 a44; };
struct S15 { u8 p[0x48]; L84* a48; K58* a4c; K50* a50; };
static inline L84* newK84(void) {
    L84* o = (L84*)fn_80079150(0x84);
    if (o != NULL) {
        gInit((G40*)o, 0, 0x1c, 0x260, 0xe4, 0x260, 0xc8, 0x226, 0x10);
        o->w.vt = lbl_8038CD00;
        o->a4c = 0;
        o->a50 = 1;
        o->a51 = 0;
        o->a52 = 0;
        o->a56 = -0x8000;
        o->a58 = -0x8000;
        o->a5a = 0;
        o->a5c = 3;
        o->a5e = 0x1e;
        o->a60 = 0.0f;
        o->a64 = 0;
        o->a70 = 0;
        {LN* l = &o->l74; l->next = l; l->prev = l;}
        o->a7c = 0;
        ((Lst*)o)->v2C();
    }
    return o;
}
static inline K58* newK58(void) {
    K58* o = (K58*)fn_80079150(0x58);
    if (o != NULL) {
        wfInit(&o->w, 0x20, 0xc0, 0x120, 0x19c, 0x100, 0xdc, 0x1c2, 0x10);
        o->w.vt = lbl_8038CE68;
        o->a40 = 0;
        o->a44 = 0;
        o->a45[7] = 0; o->a45[6] = 0; o->a45[5] = 0; o->a45[4] = 0; o->a45[3] = 0; o->a45[2] = 0; o->a45[1] = 0; o->a45[0] = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline K50* newK50(void) {
    K50* o = (K50*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x129, 0x12d, 0x241, 0x19c, 0x118, 0x6f, 0x1c2, 0x10);
        o->w.vt = lbl_8038CE30;
        o->a40 = 0;
        o->a44 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = *(u8**)(u + 0xe8)) l->v30(u); }
void fn_8021FA30(S15* s) {
    {
    L84* o = (L84*)fn_80079150(0x84);
    if (o != NULL) {
        gInit((G40*)o, 0, 0x1c, 0x260, 0xe4, 0x260, 0xc8, 0x226, 0x10);
        o->w.vt = lbl_8038CD00;
        o->a4c = 0;
        o->a50 = 1;
        o->a51 = 0;
        o->a52 = 0;
        o->a56 = -0x8000;
        o->a58 = -0x8000;
        o->a5a = 0;
        o->a5c = 3;
        o->a5e = 0x1e;
        o->a60 = 0.0f;
        o->a64 = 0;
        o->a70 = 0;
        {LN* l = &o->l74; l->next = l; l->prev = l;}
        o->a7c = 0;
        ((Lst*)o)->v2C();
    }
        s->a48 = o;
        if (o != NULL) o->w.rc++;
    }
    s->a48->w.id = 0x81;
    s->a48->w.a28 = 8;
    s->a48->a50 = 0;
    addAll((Lst*)s->a48, (u8*)lbl_804CB814[0]);
    addAll((Lst*)s->a48, (u8*)lbl_804CB814[0xf]);
    {
        L84* l = s->a48;
        l->a7c = fn_8021FEC8;
        l->a80 = 0;
    }
    fn_801E5448(s, s->a48);
    {
        K58* r = newK58();
        s->a4c = r;
        if (r != NULL) r->w.rc++;
    }
    s->a4c->w.id = 0x82;
    s->a4c->w.a28 = 8;
    s->a4c->a40 = fn_801E7A28(s->a48);
    fn_801E5448(s, s->a4c);
    {
        K50* r = newK50();
        s->a50 = r;
        if (r != NULL) r->w.rc++;
    }
    s->a50->w.id = 0x83;
    s->a50->w.a28 = 8;
    s->a50->a44 = 1;
    s->a50->a40 = fn_801E7A28(s->a48);
    fn_801E5448(s, s->a50);
}
int fn_80112364(void*, int, int, int, int);
class LS2 { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(int); virtual int v34(); virtual int v38(int); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual u32 v4C(); };
struct Bf { u8 p5[5]; u8 b0 : 2; u8 fl : 1; u8 b3 : 5; };
struct S16 { u8 p[0x40]; u32 a40; u8 p44[0x28]; Wy* a6c; struct LS3 { LS2* d; }* dummy; u8 p74[0x10]; f32 a84; struct { u8 p[0x10]; void* a10; u8 p14[0x4c]; void* a60; u8 p64[0x28]; const char* a8c; u8 p90[0x14]; const char* aa4; }* a88; };
struct LI3 { void* vt; u8 p[0x6c]; Bf* a70; };
#define L70(s) (*(LI3**)((u8*)(s) + 0x70))
}
