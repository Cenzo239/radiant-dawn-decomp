/* fn_80141650 (0x77C): draws a map-model layer by texture projection (names guessed): two texture passes into their
 * own TEV registers, an optional pulsing tint (mm->x64 == 1), and a last pass that blends the two registers with the
 * projected map texture. Sibling of fn_80141DCC, fn_801420B0 and fn_80142D90 (same projection block).
 *
 * What the register allocation needs:
 *   - opt_lifetimes off: the original keeps each variable in one register for the whole function. x and z stay in one
 *     FP register through both of their definitions, `arg` holds the second register's colour argument in the tint
 *     block and in the last pass, and `sel` holds the konst selector there and the first register's argument here.
 *   - fn_8001EF44 takes its two float bounds first.
 *   - 64.0f is a named local, so that x and z get their FP registers before it. */
#include "game/rL_80133EB4/types.h"
struct Mtx { f32 m[12]; };
struct Tex { u8 p[0x20]; };
struct Color { u8 r, g, b, a; };
struct F { Mtx mo; Mtx mq; Mtx mv; Mtx ml; Mtx mp; };
struct Ent { u8 pad[4]; u16 x4; };
struct Tbl { u8 pad[0x14]; Ent* x14; };
struct Wk { u8 pad[0x30]; int x30; };
struct Obj { u8 pad[8]; u8 r, g, b, a; };
struct MM {
    u8 pad0[0x14];
    Wk* x14;
    u8 pad18[0x64 - 0x18];
    u8 x64, x65;
    Color x66;
    u8 pad6a[0xAB - 0x6A];
    s8 xab, xac;
    u8 pad[0xCC - 0xAD];
    u8 xcc;
    u8 padcd[0xD0 - 0xCD];
    f32 scale;
    u8 padd4[0xE4 - 0xD4];
    u8 xe4[0x30];
};
extern "C" {
extern MM* fn_8013B9A8(void);
extern void fn_8001E6D0(void*, void*);
extern void fn_80312DB4(void*, Vec*, Vec*);
extern void fn_80312378(void*, void*, void*);
extern void fn_80312AC0(void*, Vec*, Vec*, Vec*);
extern void fn_80312D2C(void*, f32, f32, f32, f32, f32, f32, f32, f32);
extern void fn_80019D9C(void*);
extern int fn_80011E28(void);     /* GMaterial_AllocTevStage */
extern int fn_80011F38(void);     /* GMaterial_AllocTexCoord */
extern int fn_80011EB4(void);     /* GMaterial_AllocTexMap */
extern int fn_80011FC4(void);     /* GMaterial_AllocTexMtx */
extern int fn_800120D4(void);     /* allocates a TEV colour register */
extern int fn_8001212C(int);      /* TEV register -> colour argument */
extern int fn_80012170(void);     /* allocates a konst colour register */
extern int fn_800121C8(int);      /* konst register -> selector */
extern void fn_80307F10(void*, int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_80022254(void*, int);
extern void fn_80006A64(void*, void*, int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021D18(int, int, int, int, int, int);
extern void fn_80021E20(int, int, int, int, int);
extern void fn_80021D9C(int, int, int, int, int, int);
extern void fn_80021E8C(int, int, int, int, int);
extern void fn_80021958(int, Color*);
extern f32 fn_8001EF44(f32, f32, int, int);
extern f32 fn_8001EF30(f32, f32, f32, f32);
extern void fn_80306EA0(int, Color*);
extern void fn_80021FF0(int, int);
extern void fn_800140A0(void*, void*);
extern void fn_80013CF0(void*, void*, void*);

static inline void View(MM* mm, F* f, Vec u, Vec t, Vec e) {
    fn_8001E6D0(mm->xe4, &f->mv);
    fn_80312DB4(mm->xe4, &e, &e);
    fn_80312DB4(mm->xe4, &t, &t);
    fn_80312DB4(&f->mv, &u, &u);
    fn_80312AC0(&f->mo, &e, &u, &t);
}
static inline const Vec& T(Vec& t, f32 x, f32 z) { *(int*)&t.x = 0; *(int*)&t.y = 0; *(int*)&t.z = 0; t.x = x; t.z = z; return t; }
static inline Vec Up1() { Vec u = {0.0f, 0.0f, -1.0f}; return u; }
static inline void SetK(Color c) { fn_80021958(4, &c); }

static inline Color GetC1(MM* mm) { Color k = mm->x66; return k; }
static inline Color GetC2(MM* mm) { return GetC1(mm); }
static inline void Set0(int v, Color c) { fn_80306EA0(v, &c); }
static inline void Set1(int v, Color* c) { Set0(v, *c); }
static inline void Set2(int v, Color* c) { Set1(v, c); }

#pragma opt_lifetimes off
void fn_80141650(Obj* a, void* b, Tbl* c, void* d) {
    F f;
    Tex tex;
    Color col;
    Wk* w;
    int reg2;
    int stage3;
    int konst;
    int sel;
    int n;
    void* res;
    Tbl* tbl;
    void* cam;
    Obj* obj;
    int stage1;
    int coord2;
    int coord1;
    int stage2;
    int map1;
    int map2;
    int mtx;
    int coord4;
    int stage4;
    int map4;
    MM* mm;
    int arg;
    int v;
    int reg1;
    /* cast copies: they rank with the locals above, a plain parameter would come after all of them */
    obj = (Obj*)(void*)a;
    cam = (void*)(int)b;
    tbl = (Tbl*)(void*)c;
    res = (void*)(int)d;
    mm = fn_8013B9A8();
    if (mm == 0) return;
    w = mm->x14;
    if (w == 0) return;
    fn_80019D9C(&f.ml);
    f32 k5 = 5.0f * mm->scale;
    f32 y;
    f32 s;
    f32 x;
    f32 z;
    f32 half;
    z = 0x40 - mm->xac;
    x = 0x40 - mm->xab;
    z = k5 * z;
    half = 64.0f;
    s = half * k5;
    x = k5 * x;
    y = s;
    {
        Vec t;
        Vec e = {0.0f, 1.0f, 0.0f};
        e.x = x;
        e.z = z;
        View(mm, &f, Up1(), T(t, x, z), e);
    }
    if (mm->xcc) { f32 k = -1.0f; y = s * k; }
    fn_80312D2C(&f.mq, -s, s, -y, y, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_80312378(&f.mo, &f.ml, &f.mo);
    fn_80312378(&f.mq, &f.mo, &f.mp);
    col.r = obj->r * 255 / 128;
    col.g = obj->g * 255 / 128;
    col.b = obj->b * 255 / 128;
    col.a = obj->a * 255 / 255;
    SetK(col);
    n = tbl->x14->x4;
    fn_80006A64(res, &tex, n);
    coord1 = fn_80011F38();
    stage1 = fn_80011E28();
    map1 = fn_80011EB4();
    reg1 = fn_800120D4();
    fn_80022254(&tex, map1);
    fn_80021CB4(stage1, coord1, map1, 4);
    fn_80021F7C(coord1, 0, 4, 0x3C);
    fn_80021D18(stage1, 0, 0, 0, 1, reg1);
    fn_80021E20(stage1, 0xF, 8, 0xA, 0xF);
    fn_80021D9C(stage1, 0, 0, 0, 1, reg1);
    fn_80021E8C(stage1, 7, 7, 7, 7);
    coord2 = fn_80011F38();
    stage2 = fn_80011E28();
    map2 = fn_80011EB4();
    reg2 = fn_800120D4();
    fn_80022254(&tex, map2);
    fn_80021CB4(stage2, coord2, map2, 4);
    fn_80021F7C(coord2, 0, 5, 0x3C);
    fn_80021D18(stage2, 0, 0, 0, 1, reg2);
    fn_80021E20(stage2, 0xF, 8, 0xA, 0xF);
    fn_80021D9C(stage2, 0, 0, 0, 1, reg2);
    fn_80021E8C(stage2, 7, 7, 7, 7);
    if (mm->x64 == 1) {
        fn_80011F38();
        stage3 = fn_80011E28();
        arg = fn_8001212C(reg2);
        konst = fn_80012170();
        sel = fn_800121C8(konst);
        col = GetC2(mm);
        v = fn_8001EF44(0.0f, 255.0f, 0x1000, w->x30);
        if (v >= 0x80) {
            v -= 0x80;
            fn_80021D18(stage3, 0, 0, 0, 1, reg2);
        } else {
            v = 0x80 - v;
            col.r = (int)col.r >> 1;
            col.g = (int)col.g >> 1;
            col.b = (int)col.b >> 1;
            fn_80021D18(stage3, 1, 0, 0, 1, reg2);
        }
        col.r = fn_8001EF30(0.0f, col.r, 128.0f, v);
        col.g = fn_8001EF30(0.0f, col.g, 128.0f, v);
        col.b = fn_8001EF30(0.0f, col.b, 128.0f, v);
        Set2(konst, &col);
        fn_80021FF0(stage3, sel);
        fn_80021CB4(stage3, 0xFF, 0xFF, 4);
        fn_80021E20(stage3, 0xF, arg, 0xE, arg);
        fn_80021D9C(stage3, 0, 0, 0, 1, reg2);
        fn_80021E8C(stage3, 7, 7, 7, 7);
    }
    mtx = fn_80011FC4();
    fn_80307F10(&f.mp, mtx, 0);
    coord4 = fn_80011F38();
    fn_80021F7C(coord4, 0, 0, mtx);
    stage4 = fn_80011E28();
    map4 = fn_80011EB4();
    sel = fn_8001212C(reg1);
    arg = fn_8001212C(reg2);
    fn_80006A64(res, &tex, n + 1);
    fn_80022254(&tex, map4);
    fn_80021CB4(stage4, coord4, map4, 4);
    fn_80021D18(stage4, 0, 0, 0, 1, 0);
    fn_80021E20(stage4, sel, arg, 8, 0xF);
    fn_80021D9C(stage4, 0, 0, 0, 1, 0);
    fn_80021E8C(stage4, 7, 7, 7, 6);
    fn_800140A0(obj, cam);
    fn_80013CF0(obj, cam, tbl);
}
#pragma opt_lifetimes reset
}
