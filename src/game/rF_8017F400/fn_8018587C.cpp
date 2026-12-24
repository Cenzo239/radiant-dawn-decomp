/* The moving background of the menus: fn_8018587C draws one of its letters, fn_80185A10 starts it. */
#include "game/rF_8017F400/u_8018574C.h"
#pragma readonly_strings on /* the names of the processes are .rodata (lbl_8036BC6C, lbl_8036BC78) */
extern "C" {
typedef struct Tex { u8 b[0x20]; s16 w, h; } Tex;
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E174(void*, int);
extern void fn_80006A64(void*, Tex*, u16);
extern s16 fn_80305DF8(Tex*);
extern s16 fn_80305E0C(Tex*);
extern void fn_800800D4(int);
extern void fn_80080308(void);
extern void fn_8008031C(f32);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_800804D4(u8, u8, u8, u8);
extern double fn_80295534(double); /* cos */
void fn_8018587C(BackLetter* p) {
    Tex tex;
    f32 glow = (f32)fn_80295534(6.2831855f / p->period * p->time);
    f32 a = 0.5f * glow + 0.5f;
    p->time += 0.016666668f;
    if (p->time > p->period) p->time -= p->period;
    fn_80006A64(p->back->arch, &tex, (u16)p->tile);
    tex.w = fn_80305DF8(&tex);
    tex.h = fn_80305E0C(&tex);
    fn_8007E154();
    fn_8007E174(&tex, 0x20);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080388(p->x, (((int)(512.0f + p->y - p->back->scroll / 2)) & 0x1ff) - 0x20, (u16)tex.w, (u16)tex.h);
    fn_800804D4(0xc0, 0xc0, 0xff, 160.0f * a);
    fn_8008031C(-1.0f);
    fn_80080308();
}
typedef struct Rect16 { s16 x0, y0, x1, y1; } Rect16;
extern void* fn_80081050(void*, void*);
extern void* fn_800791B0(u32);
extern void* fn_8028BE18(void*, void*, void*, u32, u32);
extern void fn_80079474(void*);
extern int fn_80089C88(int);
extern BOOL fn_8017FB24(Rect16*, Rect16*);
extern void fn_8017FB88(Rect16*);
static inline void RInit(Rect16* r, s16 a, s16 b, s16 c, s16 d) { r->x0 = a; r->y0 = b; r->x1 = c; r->y1 = d; }
static inline void Mv(Rect16* r, s16 dx, s16 dy) { r->x0 += dx; r->y0 += dy; r->x1 += dx; r->y1 += dy; }
static inline s16 RnS(int n) { return fn_80089C88(n); }
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80388070[];
extern void* lbl_8038808C[];
#else
extern void fn_8018574C(BackDraw* p);
extern void fn_80185874(BackDraw* p);
/* Scripts of the processes: 0x2003 name, 0x2004 callback at the end, 0x201A call every frame, 0 end */
void* lbl_80388070[] = { /* the background */
    (void*)0x2003, (void*)"E_BackDraw",
    (void*)0x2004, (void*)fn_80185874, /* frees the pictures */
    (void*)0x201A, (void*)fn_8018574C, /* draws it */
    0,
};
void* lbl_8038808C[] = { /* a letter, a child of the background */
    (void*)0x2003, (void*)"E_BackLetter",
    (void*)0x201A, (void*)fn_8018587C,
    0,
};
#endif
void fn_80185A10(void* parent, int mode) {
    /*P*/
    Rect16* r;
    Rect16* q;
    BackDraw* m;
    void* arch;
    int left;
    Rect16* rects;
    int i;
    int tile;
    int j;
    /*Y*/
    BackLetter* sp;
/*E*/
    Tex tex;
    m = (BackDraw*)fn_80081050(lbl_80388070, parent);
    BackOpen(&m->arch, mode);
    arch = m->arch;
    left = 100;
    rects = (Rect16*)fn_8028BE18(fn_800791B0(0x110), 0, 0, 8, 0x20);
    r = rects;
    for (i = 0; i < 0x20; i++, r++) {
        tile = fn_80089C88(8) + 2;
        fn_80006A64(arch, &tex, (u16)tile);
        tex.w = fn_80305DF8(&tex);
        tex.h = fn_80305E0C(&tex);
        RInit(r, 0, 0, tex.w, tex.h);
    again:
        s16 y = RnS(0x200);
        s16 x2 = fn_80089C88((u16)tex.w + 0x260) - ((u32)(u16)tex.w >> 1);
        Mv(r, x2, y);
        q = rects;
        for (j = 0; j < i; q++, j++) {
            if (fn_8017FB24(r, q)) {
                fn_8017FB88(r);
                if (--left >= 0) goto again;
                goto next;
            }
        }
        sp = (BackLetter*)fn_80081050(lbl_8038808C, m);
        sp->x = r->x0;
        sp->y = r->y0;
        sp->tile = tile;
        sp->back = m;
        sp->period = 5.0f;
        sp->time = sp->period / 32768.0f * fn_80089C88(0x8000);
    next:;
    }
    if (rects) fn_80079474((u8*)rects - 0x10);
}
}
