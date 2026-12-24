/* fn_8022333C: draw of a vertical menu's cursor (eased towards the selected row) and, when a second
   selection is pinned, a dimmed cursor on that row. Same code as fn_801E9F38, with other constants.
   Levers (from fn_801E9F38): the function's own locals in the order below, each used once (separate row
   height, row and shift for the two blocks); `m = row * h; y = m + top;` in two statements; `x` read
   through an inline; the blend and alpha wrappers as inlines. */
#include "game/rI_801DD7D4/types.h"
extern "C" {
int fn_8028DB44(int); /* abs */
int fn_800CB0FC(int, f32);
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E720(f32);
void fn_8007E7E8(int);
void fn_800712E8(int, int, int);
}
struct Nd { u8 p[8]; void* x8; };
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[5]; int x34; Nd* x38; };
class Menu {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(Ctx*); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(int, int, int, int, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; u8 p40[0xc]; u8 a4c, a4d; u8 p4e[2]; s16 sel, pin; s16 cx, cy; s16 rowH;
};
static inline int left(Menu* o) { return o->tx; }
static inline void depth(f32 z) { fn_8007E154(); fn_8007E720(z); fn_8007E164(); }
static inline void alpha(int a) { fn_8007E154(); fn_8007E7E8(a); fn_8007E164(); }
static inline BOOL busy(Ctx* c) { BOOL b = FALSE; if (c->x2d != 0 || c->x2e != 0) b = TRUE; return b; }
extern "C" void fn_8022333C(Menu* o, Ctx* c) {
    int d;
    BOOL act;
    s16 y2;
    s16 h1;
    s16 rowH;
    int x;
    s16 y;
    s16 h2;
    s16 cx;
    o->v18(c);
    if (o->sel >= 0) {
        rowH = o->rowH;
        cx = o->cx;
        { int m = o->sel * rowH; y = m + o->ty; }
        x = left(o);
        if ((cx == -0x8000 && o->cy == -0x8000) || (fn_8028DB44(cx - x) <= 1 && fn_8028DB44(o->cy - y) <= 1)) {
            o->cx = x;
            o->cy = y;
        } else {
            o->cx = (cx + x + 1) >> 1;
            o->cy = (y + o->cy + 1) >> 1;
        }
        if (o->a4c) {
            act = FALSE;
            if (!busy(c)) {
                void* front = c->x34 ? c->x38->x8 : 0;
                if (front == o) act = TRUE;
            }
            depth(-2.0f);
            h1 = o->rowH;
            fn_800712E8(o->cx, o->cy + ((h1 - fn_800CB0FC(-1, 1.0f)) >> 1), act);
            depth(1.0f);
            o->v40(0, y, (s16)(o->ix1 - o->ix0), rowH, act);
        }
    }
    if (o->a4d) {
        o->v18(c);
        depth(-1.0f);
        { int m = o->pin * rowH; y2 = m + o->ty; }
        h2 = o->rowH;
        d = (h2 - fn_800CB0FC(-1, 1.0f)) >> 1;
        alpha(0x40);
        fn_800712E8((s16)x, y2 + d, 0);
        alpha(0x80);
    }
}
