/* The forge shop's item lists and the card selector: the small functions of 0x8021696C..0x8021CF08, in address order.
   Moved from fn_802135E0.cpp and fn_80216A8C.cpp, which feed other link units too. Class, field and local names are
   guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/forge_tu.h"
#pragma auto_inline off
#pragma use_lmw_stmw off

extern "C" {

void fn_80079210(void*);
extern VO0N* lbl_804CB5B8;
extern char lbl_803CAB38[];
void fn_80253EE4(const char*, f32);
void fn_8007E154(void);
void fn_8007E720(f32);
#if TARGET_PC
FE10_PROTO void fn_8007E174(p32arg, u32);
#else
void fn_8007E174(int, u32);
#endif
void fn_8007E164(void);
int fn_800CB0FC(f32, int);
void fn_800800D4(int);
void fn_80176F7C(int, int, int, int, int);
void fn_80080308(void);
void* fn_800D0864(const char*);

/* A list widget: cursor +0x4E, smoothed cursor position +0x50/+0x52, row height +0x54, table +0x6C, page +0x98. */
class LW { public:
 virtual int v08(); virtual int v0C(void*, int); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual s16 v34(); virtual int v38(); virtual int v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*); virtual s16 v54(); virtual int v58(int, int, int, int, int); virtual int v5C(); virtual int v60(int);
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; u8 p26[0x12]; u32 flags; u8 p3c[0x4e - 0x3c];
 s16 cur; s16 a50, a52, rowH; u8 p56[0x6c-0x56]; const ForgeRow* tbl; int a70; u8 p74[0x24]; int page; void* a9c;
};
typedef struct XY { s16 x, y; } XY;
void* fn_801E2204(void*, void*, void*);

void fn_80011CBC(void*, void*);
extern void* lbl_8038FAA0[];
void fn_8021721C(void*);
void fn_80006EE0(void*);
#if TARGET_PC
FE10_PROTO void fn_8023F1A8(ptr32<const void>);
#else
void fn_8023F1A8(void*);
#endif
void fn_801E2E00(void*, int);
struct S6C { void* vt; u8 p[0x5c]; void* a60; void* a64; void* a68; };
S6C* fn_8021696C(S6C* o, int del) {
    if (o != NULL) {
        o->vt = lbl_8038FAA0;
        if (o->a60 != NULL) fn_80011CBC(fn_8021721C, o->a60);
        if (o->a64 != NULL) fn_80011CBC(fn_80006EE0, o->a64);
        if (o->a68 != NULL) fn_80011CBC(fn_8023F1A8, o->a68);
        fn_801E2E00(o, 0);
        if (del > 0) fn_80079210(o);
    }
    return o;
}

u32 fn_80216A1C(const LW* o) {
    u32 r[3]; XY p;
    s16 h = o->rowH;
    int c = ((VO0N*)o)->v34();
    int m = c * h;
    int y = m + o->ty;
    p.x = o->tx;
    p.y = y;
    return *(u32*)fn_801E2204((void*)o, r, &p);
}

/* fn_80216A8C: loads the model, material and texture files "xwp/forge/<name>_b.*" of the selected weapon. */
struct Empty { Empty() {} char c; };
struct MslString { union { struct { u32 isLong : 1; u32 pad : 31; u32 size; char* data; } l; struct { u8 isLong : 1; u8 size : 7; char data[11]; } s; }; };
u32 strlen(const char*);
void fn_80024EFC(MslString*, u32);
MslString* fn_800250B0(MslString*, u32, u32, const char*, const char*, Empty);
void fn_8021D7E0(MslString*, MslString*, const char*);
void* fn_80006E1C(void);
void* fn_8023F1A4(const char*, int);
void fn_80009090(void*, const char*);
void fn_80009030(void*, const char*);
void fn_800090F0(void*, const char*);
void fn_80006F20(void*);
void fn_80108618(void*, void*);
struct St { u8 p[0x64]; u32* a64; void* a68; };
static inline char* strData(MslString* s) { return s->l.isLong == 0 ? s->s.data : s->l.data; }
static inline void strZero(MslString* s) { *(u32*)s = 0; ((u32*)s)[1] = 0; ((u32*)s)[2] = 0; }
static inline void strFree(MslString* s) { if (s->l.isLong != 0) fn_80079210(s->l.data); }
static inline void ap0(MslString* s, u32 o, const char* a, Empty e) { fn_800250B0(s, o, 0, a, a + strlen(a), e); }
static inline void w1(MslString* s, u32 o, const char* a) { ap0(s, o, a, Empty()); }
#pragma use_lmw_stmw on
void fn_80216A8C(St* o, u8*** w) {
    MslString st;
/*P*/
    const char* p;
    const char* p2;
    u32 n;
    const char* p3;
    u32 n3;
    u32 n2;
/*E*/
    if (o->a64 != NULL) fn_80011CBC(fn_80006EE0, o->a64);
    if (o->a68 != NULL) fn_80011CBC(fn_8023F1A8, o->a68);
    if (w != NULL && *w != NULL) {
    o->a64 = (u32*)fn_80006E1C();
    strZero(&st);
    p = "xwp/";
    n = strlen(p);
    fn_80024EFC(&st, n);
    {Empty e; fn_800250B0(&st, 0, 0, p, p + n, e);}
    p2 = "forge/";
    if (st.l.isLong == 0) n2 = st.s.size; else n2 = st.l.size;
    ap0(&st,n2,p2,Empty());
    p3 = (const char*)(**w + 4);
    if (st.l.isLong == 0) n3 = st.s.size; else n3 = st.l.size;
    w1(&st,n3,p3);
    {
        MslString t;
        fn_8021D7E0(&t, &st, "_b.cmp");
        o->a68 = fn_8023F1A4(strData(&t), 0);
        strFree(&t);
    }
    {
        MslString t;
        fn_8021D7E0(&t, &st, "_b.g");
        fn_80009090(o->a64, strData(&t));
        strFree(&t);
    }
    {
        MslString t;
        fn_8021D7E0(&t, &st, "_b.gs");
        fn_80009030(o->a64, strData(&t));
        strFree(&t);
    }
    {
        MslString t;
        fn_8021D7E0(&t, &st, "_b.tpl");
        fn_800090F0(o->a64, strData(&t));
        strFree(&t);
    }
    *o->a64 |= 0xF0210000;
    fn_80006F20(o->a64);
    fn_80108618(o->a64, w);
    strFree(&st);
    }
}
#pragma use_lmw_stmw off

void fn_80072ACC(int, int, int, int, int, int, int);
void fn_80216D74(void* o, int x, int y, int w, int h, int c) {
    fn_80072ACC(x + (w >> 1), y + (h >> 1), w, 0x18, 0x19, 0x4c, c);
}

int fn_8028DB44(int);
void fn_800712E8(int, int, int);
void fn_8007E7E8(int);
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct { u8 p[8]; void* a8; }* a38; };
static inline BOOL ctxBusy(Ctx* c) { BOOL b = FALSE; if (c->a2d != 0 || c->a2e != 0) b = TRUE; return b; }
static inline void* ctxTop(Ctx* c) { return c->a34 != 0 ? c->a38->a8 : NULL; }
static inline int ctxSel(Ctx* c, void* o) { int sel = 0; if (!ctxBusy(c)) { if (ctxTop(c) == o) sel = 1; } return sel; }

void fn_80216DA0(LW* o, Ctx* c) {
    s16 w, h, tx;
    int sel;
    s16 ax;
    s16 y;
    s16 hh;
    o->v18(c);
    w = o->ix1 - o->ix0;
    h = o->rowH;
    {
        int k = ((VO0N*)o)->v34();
        int m = k * h;
        ax = o->a50;
        tx = o->tx;
        y = m + o->ty;
    }
    {
    s16 ay;
    if (ax == -0x8000 || (ay = o->a52) == -0x8000 || (fn_8028DB44(ax - tx) <= 1 && fn_8028DB44(ay - y) <= 1)) {
        o->a50 = tx;
        o->a52 = y;
    } else {
        o->a50 = (ax + tx + 1) >> 1;
        o->a52 = (y + o->a52 + 1) >> 1;
    }
    }
    if (((VO0N*)o)->v3C() != 0) {
        sel = 0; if (!ctxBusy(c)) { if (ctxTop(c) == o) sel = 1; }
        fn_8007E154();
        fn_8007E720(-2.0f);
        fn_8007E164();
        {
            hh = o->rowH;
            fn_800712E8(o->a50, o->a52 + ((hh - fn_800CB0FC(1.0f, -1)) >> 1), sel);
        }
        fn_8007E154();
        fn_8007E720(3.0f);
        fn_8007E164();
        o->v58((s16)(tx - o->tx), y, w, h, sel);
    }
    fn_8007E154();
    fn_8007E7E8(0x80);
    fn_8007E164();
}

void fn_80216F84(LW* o, void* a) {
    s16 n = o->v54();
    s16 c = o->v34();
    if (!inputBlocked()) {
        int a = ((VO0N*)lbl_804CB5B8)->v3C();
        int b = lbl_804CB5B8->v48();
        s16 old = o->cur;
        if (a & 0x800008) {
            if (c == 0) {
                if (a == b) o->cur = n - 1;
            } else {
                o->cur = old - 1;
            }
        } else if (a & 0x400004) {
            if (c == n - 1) {
                if (a == b) o->cur = 0;
            } else {
                o->cur = old + 1;
            }
        }
        if (old != o->cur) {
            fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
        }
    }
}

void fn_802170D8(LW* o) { o->v24(); }

int fn_80217220(LW* o, int i) {
    const ForgeRow* s = o->tbl + i * 10;
    int r = 0;
    int j;
    for (j = 0; j < 10; j++) {
        if (s->item != NULL) { r = 1; break; }
        s++;
    }
    return r;
}

int fn_802172F8(LW* o) { return o->v34(); }

/* help message ids of the six weapon kinds */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_8038F758[];
#else
/* .sdata2 order: the unit's 2.0f (lbl_804CFBA8) comes before the short strings of this table, although its first load is
   in fn_80217CD4: a function between fn_802170E8 and this one that the original link dropped must have made it (three
   strings of the pool have no user there either, see forge_tu.h). This dead helper (force_active off, dead-stripped;
   declared, so that the source generator keeps it) makes it here. */
void fe10_sdata2_order_80217328(void);
#pragma push
#pragma force_active off
void fe10_sdata2_order_80217328(void) { volatile f32 f; f = 2.0f; }
#pragma pop
#pragma push
#pragma pool_strings off
static const char* lbl_8038F758[6] = { "MH_BSWORD", "MH_BLANCE", "MH_BAXE", "MH_BBOW", "MH_BKNIFE", "MH_BMAGIC" };
#pragma pop
#endif
const char* fn_80217328(LW* o) { return lbl_8038F758[o->v34()]; }

void fn_801D95A0(int, int, int, int);
void fn_80217368(LW* o) {
    o->v14();
    fn_801D95A0(0, 0, (s16)(o->x1 - o->x0), 0x10);
}

void fn_80217638(LW* o) { if (o->a70 != 1) o->v24(); }

void fn_801D9788(int, int, u32);
void fn_80217658(LW* o) {
    o->v14();
    fn_801D9788(0, 0, o->flags);
}

void fn_80107C80(void*, int, int, int);
void fn_802176A0(LW* o, void* a) {
    o->v30();
    o->v18(a);
    fn_8007E154();
    fn_8007E720(-1.0f);
    fn_8007E174(0, (u16)(o->flags | 3));
    fn_8007E164();
    { void* m = *(void**)((u8*)o + 0x40); int x = o->tx; int y = o->ty; if (m != NULL) {
        fn_80107C80(m, 1, x, y);
    } }
}

s16 fn_802179DC(LW* o) {
    const ForgeRow* s = o->tbl + o->page * 10;
    s16 n = 0;
    int j;
    for (j = 0; j < 10; j++) {
        if (s->item != NULL) n++;
        s++;
    }
    return n;
}

void* fn_8010B228(const char*); /* item by its id */
void
#if TARGET_PC
*
#endif
fn_80217ABC(const LW* o) {
    const ForgeRow* s = o->tbl + o->page * 10;
    s16 c = ((LW*)o)->v34();
    s16 n = 0;
    int j;
    for (j = 0; j < 10; j++, s++) {
        if (s->item != NULL && n++ == c) break;
    }
#if TARGET_PC
    return fn_8010B228(s->item);
#else
    fn_8010B228(s->item);
#endif
}

u32 fn_80217BC4(const LW* o) {
    u32 r[3]; XY p;
    s16 h = o->rowH;
    int c = ((VO0N*)o)->v34();
    int m = c * h;
    int y = m + o->ty;
    p.x = 0;
    p.y = y;
    return *(u32*)fn_801E2204((void*)o, r, &p);
}

void fn_801D9818(int, int, int, int, int, u32);
void fn_80217C34(LW* o) {
    o->v14();
    {
        s16 w = o->x1 - o->x0;
        s16 n = o->v54();
        fn_801D9818(0, 0, w, o->v34(), n, o->flags);
    }
}

void fn_800CB3A8(f32, f32, int, int, int, int, int, void*, ...);
void fn_80080ABC(f32, int);
void fn_801D8ADC(int, int, int, int);
void fn_80217CD4(LW* o, int x, int y, const char* msg, int n) {
    s16 h = o->rowH;
    s16 w = (s16)(o->ix1 - o->ix0) - 0x65 - o->tx * 2;
    int t = (h - fn_800CB0FC(1.0f, -1)) >> 1;
    fn_8007E154();
    fn_8007E174(0, (u16)(o->flags | 3));
    fn_8007E164();
    t = (int)y + (int)t;
    fn_800CB3A8(1.0f, 0.0f, (s16)(x + 8), (s16)t, 0x1d, 1, 0, fn_800D0864(msg));
    fn_800800D4(5);
    fn_80080ABC(2.0f, 1);
    fn_80176F7C(x + w - 8, t, 0, 0, n);
    fn_80080308();
    fn_801D8ADC(x, (s16)(y + o->rowH - 10), w, 0x10);
}

void fn_80218448(LW* o, Ctx* c) {
    s16 hh;
    s16 h;
    int sel;
    s16 ax, ay, y;
    o->v18(c);
    h = o->rowH;
    { int k = ((VO0N*)o)->v34(); y = k * h; }
    ax = o->a50;
    if (ax == -0x8000 || (ay = o->a52) == -0x8000 || (fn_8028DB44(ax) <= 1 && fn_8028DB44(ay - y) <= 1)) {
        o->a50 = 0;
        o->a52 = y;
    } else {
        o->a50 = (ax + 1) >> 1;
        o->a52 = (y + o->a52 + 1) >> 1;
    }
    if (((VO0N*)o)->v3C() != 0) {
        sel = ctxSel(c, o);
        fn_8007E154();
        fn_8007E720(-2.0f);
        fn_8007E164();
        hh = o->rowH;
        { int d = (hh - fn_800CB0FC(1.0f, -1)) >> 1; fn_800712E8(o->a50, d + o->a52 + 8, sel); }
    }
    fn_8007E154();
    fn_8007E7E8(0x80);
    fn_8007E164();
}

void* fn_80110BB4(void*, void*);
void fn_802185D4(LW* o, void* a) {
    s16 c = o->v34();
    fn_80216F84(o, a);
    if (c != o->v34()) {
        const ForgeRow* s = o->tbl + o->page * 10;
        s16 k = o->v34();
        int j;
        s16 n = 0;
        for (j = 0; j < 10; j++, s++) {
            if (s->item != NULL && n++ == k) break;
        }
        fn_80110BB4(&o->a70, fn_8010B228(s->item));
        o->v50(&o->a70);
        *(void**)((u8*)o->a9c + 0x40) = &o->a70;
    }
}

void fn_80111FE4(void*, void*);
void* fn_80110F08(void*);
struct C4 { u8 r, g, b, a; };
struct It { u8 p[5]; u8 fl; u8 p6[0x18]; s8 a1e, a1f, a20, a21; u8 a22[4]; };
#define COLK 0x80,0x80,0x80,0xff
void fn_80218A48(LW* o, It* it) {
    It* old = *(It**)&o->a70;
    if (old != NULL) old->fl &= ~0x20;
    *(It**)&o->a70 = it;
    if (!(it->fl >> 5 & 1)) {
        fn_80111FE4(*(It**)&o->a70, fn_80110F08(it));
        (*(It**)&o->a70)->a1e = 0;
        (*(It**)&o->a70)->a1f = 0;
        (*(It**)&o->a70)->a20 = 0;
        (*(It**)&o->a70)->a21 = 0;
        {
            It* q;
            C4 c = {COLK};
            q = *(It**)&o->a70;
            q->a22[0] = c.r;
            q->a22[1] = c.g;
            q->a22[2] = c.b;
            q->a22[3] = c.a;
        }
        (*(It**)&o->a70)->fl |= 0x20;
    }
    o->v50(*(It**)&o->a70);
    *(int*)((u8*)*(void**)((u8*)o + 0x1b8) + 0x40) = o->a70;
}

/* help message ids of the lines of the forging window: might, hit, critical, weight, colour, decide, go back */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_8038F788[];
#else
#pragma push
#pragma pool_strings off
static const char* lbl_8038F788[7] = { "MH_BATK", "MH_BHIT", "MH_BCRIT", "MH_BWGT", "MH_BCOL", "MH_BDECIDE", "MH_GOBACK" };
#pragma pop
#endif
const char* fn_80218B38(LW* o) { return lbl_8038F788[o->v34()]; }

u32 fn_80218B78(const LW* o) {
    u32 r[3]; XY p;
    s16 h = o->rowH;
    s16 c = ((LW*)o)->v34();
    s16 x = o->tx;
    s16 y = o->ty;
    switch (c) {
    case 0: case 1: case 2: case 3:
        y += c * h;
        break;
    case 4:
        y = 0x98;
        break;
    case 5:
        y = 0xc4;
        break;
    case 6:
        y = 0xe5;
        break;
    }
    p.x = x;
    p.y = y;
    return *(u32*)fn_801E2204((void*)o, r, &p);
}

void fn_801DA350(int, int, int, u32);
void fn_80218C34(LW* o) {
    o->v14();
    fn_801DA350(0, 0, (s16)(o->x1 - o->x0), o->flags);
}

class LX { public:
 virtual int v08(); virtual int v0C(void*, int); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(int); virtual int v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*);
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; s16 a26; u8 p28[0x54-0x28];
 s16 rowH; u8 p56[0x88-0x56]; void* a88;
};
struct WD { WF w; void* a40; };
static inline s16 wW(WF* w) { return w->x1 - w->x0; }
static inline s16 wH(WF* w) { return w->y1 - w->y0; }
static inline void setI(WF* w, s16 a, s16 b, s16 c, s16 d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
void fn_8021A27C(LX* o) {
    setI((WF*)o, 4, 4, wW((WF*)o) - 4, wH((WF*)o) - 4);
    o->tx = 0x12;
    o->ty = 8;
    o->rowH = 0x1c;
    o->v38(0);
    o->v50(0);
    if (o->a88 != NULL) {
        o->v0C(o->a88, 0);
    }
    {
        WD* d = (WD*)fn_80079150(0x44);
        if (d != NULL) {
            s16 a = o->a26;
            wfInit(&d->w, -4, -0x1c, 0x100, 4, 0x104, 0x20, a - 5, 0x10);
            d->w.vt = lbl_8038FA04;
            d->a40 = 0;
            ((VO0N*)d)->v2C();
        }
        o->a88 = d;
        fn_801E2F40(o, d);
    }
}

void fn_8021A434(LW* o, void* a) {
    *(void**)&o->a70 = a;
    o->v50(a);
    *(int*)((u8*)*(void**)((u8*)o + 0x88) + 0x40) = o->a70;
}

void fn_801DA618(int, int, int, u32);
void fn_8021A89C(LW* o) {
    o->v14();
    fn_801DA618(0, 0, (s16)(o->x1 - o->x0), o->flags);
}

void fn_801DAE3C(int, int, int);
void fn_8021B408(LW* o) { o->v14(); fn_801DAE3C(0, 0, 0x10); }

class V343 { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(int);
};
void fn_8021BA28(V343* o, int a) { o->v30(); o->v34(a); }

extern void* lbl_8038F868[];
void fn_8021BFBC(void*);
struct S4C { void* vt; u8 p[0x44]; void** a48; };
S4C* fn_8021BA84(S4C* o, int del) {
    if (o != NULL) {
        o->vt = lbl_8038F868;
        if (o->a48 != NULL) {
            *o->a48 = NULL;
            fn_80011CBC(fn_8021BFBC, o->a48);
        }
        if (del > 0) fn_80079210(o);
    }
    return o;
}

f64 fn_80295A9C(f64, f64);
struct A44 { u8 p[0x44]; f32 a44; };
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; A44* a40; };
void fn_8021C1B0(S44* o) {
    f32 v = o->a3c;
    A44* t = o->a40;
    t->a44 = fn_80295A9C(v, 360.0);
}

class V3C { public: virtual int v08(); virtual int v0C(void*, int); };
void fn_8021C638(V3C* o, int i) {
    void** s = (void**)o + 0x13 + i;
    if (*s != NULL) {
        o->v0C(*s, 0);
        *s = NULL;
    }
}

u32 fn_8021C68C(const u8* o) {
    u32 r; XY p;
    p.y = *(s16*)(o + 0x20) + 0x5b;
    p.x = *(s16*)(o + 0x1e) + *(s16*)(o + 0x6a) * 0x78 + 0x3c;
    return *(u32*)fn_801E2204((void*)o, &r, &p);
}

void memcpy(void*, const void*, u32);
void fn_8021C6DC(u8* o) { memcpy((u8*)lbl_803CAB38 + 0x94, o + 0x62, 6); }

void fn_8021CBC8(u8* o) {
    if (!inputBlocked() && o[0x60] == 1) {
        int a = ((VO0N*)lbl_804CB5B8)->v3C();
        int b = lbl_804CB5B8->v48();
        s16 old = *(s16*)(o + 0x6a);
        if (a & 0x100001) {
            if (old > 0) {
                *(s16*)(o + 0x6a) = old - 1;
            } else {
                if (a == b) *(s16*)(o + 0x6a) = 4;
            }
        } else if (a & 0x200002) {
            if (old < 4) {
                *(s16*)(o + 0x6a) = old + 1;
            } else {
                if (a == b) *(s16*)(o + 0x6a) = 0;
            }
        }
        if (old != *(s16*)(o + 0x6a)) {
            fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
        }
    }
}

void fn_8021CCE0(LW* o) { o->v24(); }

/* fn_8021CCF0: makes a card show row `k` of the card table "FSHOP_CARD_DATA" (a count, then 0xC-byte rows). */
void* fn_80077064(const char*);
void fn_8021CCF0(u8* o, s8 k) {
    u8* d = (u8*)fn_80077064("FSHOP_CARD_DATA") + 4;
    o[0x40] = k;
    *(u8**)(o + 0x44) = d + k * 0xc;
}

void* fn_8021CD4C(u8* o) { return fn_800D0864(**(const char***)(o + 0x44)); }
u32 fn_8021CD58(u8* o) { return *(u32*)(o + 0x44) + 4; }

void fn_801DAEF4(int, int, int, int, u32);
void fn_8021CD64(LW* o) {
    o->v14();
    fn_801DAEF4(0, 0, (s16)(o->x1 - o->x0), (s16)(o->y1 - o->y0), o->flags);
}

/* fn_8021CDCC: one centred line of a card: the message `m` with the bonus `k`, or with dashes when there is none. */
int fn_800CA3DC(f32, const void*, int);
void fn_80290D04(void*, int, const char*, ...);
void fn_8021CDCC(LW* o, s16 x, s16 y, const char* m, int k) {
    char buf[0x40];
    int fh;
    s16 w = (s16)(o->ix1 - o->ix0) - o->tx * 2;
    fh = (0x1b - fn_800CB0FC(1.0f, -1)) >> 1;
    fn_8007E154();
    fn_8007E174(0, (u16)(o->flags | 3));
    fn_8007E164();
    if (k > 0) {
        fn_80290D04(buf, 0x40, "%s  #C%02x+%2d", fn_800D0864(m), 4, k);
    } else {
        fn_80290D04(buf, 0x40, "%s  ---", fn_800D0864(m));
    }
    {
        int tw = fn_800CA3DC(1.0f, buf, -1);
        fn_800CB3A8(1.0f, 0.0f, (s16)(x + ((w - tw) >> 1)), (s16)(y + fh), 1, 1, 0, buf);
    }
}
}
