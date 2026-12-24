/* fn_802173C0: draw of a six-row list window. Each row gets its name (colour 1 when the row can be picked, 0 when
 * not), the line under it and its icon; the draw is then forwarded to the child list. Struct, field and local
 * names are guesses.
 * Levers:
 *  - the centring offsets `ty` and `ty2` are s16 (no extsh comes out): they are coloured before the hoisted lis of
 *    lbl_803E7290, like `ty` in fn_8021B444;
 *  - the name lookup is a nested call argument instead of a named local (saved registers of `col` and the string);
 *  - `tbl` declared before `en`; the list node is a caller local passed by reference, as in fn_8021C6FC. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
extern "C" {
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, u32);
void fn_8007E720(f32);
int fn_800CA3DC(f32, const char*, int);
int fn_800CB0FC(f32, int);
void fn_800CB3A8(f32, f32, int, int, int, int, int, const char*, ...);
const char* fn_800D0864(const char*);
void fn_801D8ADC(int, int, int, int);
extern char lbl_80371974[];
extern const char* lbl_803718F0[];
extern u8 lbl_803E7290[];
typedef void (RObj::*MF)(void*);
struct FnT { MF f; void* arg; };
extern MF lbl_8038F770;
struct D44 { u8 p[0x44]; };
/* icon font: v18 draws, v4c is the width, v50 the height */
struct FontV : D44 {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(int, int, const char*);
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30();
    virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual int v4c(); virtual int v50();
};
#define FONT ((FontV*)lbl_803E7290)
struct Row { const char* name; u8 p4[0x74]; };
class MV { public:
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(void*); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(void*); virtual int v60(int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; int a40; LNode a44; u8 p50[4]; s16 rowH; u8 p56[0x16]; Row* rows; int a70;
};
static inline FnT forEach(LNode*& n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* .sdata2 order: the TU's 2.0f (lbl_804CFBA8) comes right after fn_802170E8's constants, although its first load
   is in fn_80217CD4, behind this function's 0.2f (a function here that the link dropped must have made it). This
   dead helper (force_active off, dead-stripped; declared, so the TU generator keeps it) makes it here. */
void fe10_sdata2_order_802173C0(void);
#pragma push
#pragma force_active off
void fe10_sdata2_order_802173C0(void) { volatile f32 f; f = 2.0f; }
#pragma pop
/* The two 8-byte strings of fn_80217328's table lbl_8038F758 (its longer ones are in .rodata, from lbl_803718C0). */
extern const char lbl_804CFBB0[] = "MH_BAXE";
extern const char lbl_804CFBB8[] = "MH_BBOW";
#endif

void fn_802173C0(MV* o, void* a) {
    Row* tbl;
    int en;
    s16 ty;
    s16 ty2;
    int x;
    s16 y;
    int h2;
    int h1;
    int w;
    u16 col;
    int i;
    LNode* e;
    LNode* n;

    o->v5c(a);
    o->v18(a);
    x = o->tx;
    y = o->ty;
    w = (s16)((s16)(o->ix1 - o->ix0) - x * 2);
    h1 = o->rowH;
    ty2 = (h1 - FONT->v50()) >> 1;
    h2 = o->rowH;
    ty = (h2 - fn_800CB0FC(1.0f, -1)) >> 1;
    fn_800CA3DC(1.0f, fn_800D0864(lbl_80371974 + 0x81), -1);
    for (i = 0; i < 6; i++) {
        tbl = o->rows;
        fn_8007E154();
        fn_8007E174(0, (u16)(o->flags | 3));
        fn_8007E164();
        en = 0;
        if (o->a70 == 1 || o->v60(i) != 0) en = 1;
        col = en ? 1 : 0;
        fn_800CB3A8(1.0f, 0.0f, (s16)(x + FONT->v4c() + 4), (s16)(y + ty), col, 1, 0, fn_800D0864(tbl[i].name));
        fn_8007E154();
        fn_8007E720(0.2f);
        fn_8007E164();
        fn_801D8ADC(x, (s16)(y + o->rowH - 0xc), w, 0x10);
        fn_8007E154();
        fn_8007E720(-0.1f);
        fn_8007E164();
        FONT->v18(x, y + ty2, lbl_803718F0[i]);
        y += o->rowH;
    }
    {
        FnT f;
        f.f = lbl_8038F770;
        f.arg = a;
        e = &o->a44;
        forEach(n = o->a44.next, e, f);
    }
}
}
