/* fn_8022A8A0: draws the character grid of the name entry window (class with vtable lbl_80390258, made by
   fn_8022A5F8). Sets the clip rectangle, eases the scroll offset (a5c) back to 0 by a quarter of a cell per frame,
   then prints the characters of the visible rows and of the row that is scrolling in. The character under the
   cursor is printed at 1.5 times the size, centred on its cell, while the grid is the active part of the window.
   The file is C++ (virtual calls): the pragma keeps its .c name working, and `(void)` in the declarations keeps
   the TU generator from reading them as C declarations without a prototype.
   Levers: the quarter step is `/ 4.0f` (MWCC folds it to `* 0.25f` with the height as first factor; written as a
   product the constant comes first), and the character table is read into a local before firstRow() is called.
   First matched with decompdecomp agents; rewritten here as one self-contained definition. */
#pragma cplusplus on
#include "game/rI_801DD7D4/types.h"
#define FLT_EPSILON 1.1920929e-07f
extern "C" {
void fn_8007E154(void);
void fn_8007E164(void);
#if TARGET_PC
FE10_PROTO void fn_8007E174(p32arg, u16);
#else
void fn_8007E174(int, u16);
#endif
void fn_8007E74C(void*, void*);
void fn_8007E7B4(void);
int fn_800CA3DC(const char*, int, f32); /* width of a text */
int fn_800CABA0(const char*, int, f32); /* width of a character */
int fn_800CB0FC(int, f32);              /* height of a line */
void fn_800CB3A8(s16, s16, int, int, int, const char*, f32, f32, ...);
void fn_801E2104(void);                 /* callback: sets the clip rectangle */
void* fn_801E2204(void*, void*, void*); /* window position to screen position */
#if TARGET_PC
FE10_PROTO const char* fn_8022B6DC(ptr32<const void>, int, int);
#else
const char* fn_8022B6DC(void*, int, int); /* character of a cell; '\t' = empty */
#endif
struct XY { s16 x, y; };
struct Owner { u8 p[0x70]; int a70; };
class Grid {
public:
    virtual int v08(void); virtual int v0C(void); virtual int v10(void); virtual int v14(void);
    virtual void v18(void*); virtual int v1C(void); virtual int v20(void); virtual int v24(void);
    virtual int v28(void); virtual int v2C(void);
    virtual s16 cellW(void); virtual s16 cellH(void); virtual s16 firstRow(void); virtual s16 rowsShown(void);
    virtual s16 columns(void); virtual s16 rows(void);
    virtual int v48(void); virtual int v4C(void); virtual void v50(void*);
    u8 p4[0xe]; s16 ix0, iy0, ix1, iy1; u8 p1a[0x1e]; u32 flags; Owner* a3c; void* a40; u8 p44[8];
    s16 curCol, curRow; u8 p50[4]; XY clip[2]; f32 a5c;
    f32 scroll(void) const { return a5c; }
    bool active(void) const { return a3c->a70 == 1; }
};
static inline s16 sign(s16 v) { return v < 0 ? -1 : v > 0; }
void fn_8022A8A0(Grid* o, void* a) {
    int sel;
    int yo;
    int off;
    bool on;
    s16 row;
    s16 end;
    s16 y;
    s16 col;
    const char* s;
    o->v50(a);
    o->v18(a);
    s16 h = o->iy1 - o->iy0;
    s16 w = o->ix1 - o->ix0;
    o->clip[0].x = 0;
    o->clip[0].y = 0;
    o->clip[1].x = w;
    o->clip[1].y = h;
    fn_801E2204(o, &o->clip[0], &o->clip[0]);
    fn_801E2204(o, &o->clip[1], &o->clip[1]);
    fn_8007E154();
    fn_8007E74C((void*)fn_801E2104, o->clip);
    fn_8007E174(0, o->flags | 3);
    fn_8007E164();
    yo = (o->cellH() - fn_800CB0FC(-1, 1.0f)) >> 1;
    off = (int)o->scroll();
    if (o->a5c < 0.0f) {
        o->a5c += o->cellH() / 4.0f;
        if (o->a5c >= -FLT_EPSILON) o->a5c = 0.0f;
    } else if (o->a5c > 0.0f) {
        o->a5c -= o->cellH() / 4.0f;
        if (o->a5c <= FLT_EPSILON) o->a5c = 0.0f;
    }
    int dir = sign(off);
    on = o->active();
    row = dir > 0 ? -1 : 0;
    end = dir < 0 ? o->rowsShown() + 1 : o->rowsShown();
    for (; row < end; row++) {
        if (row + o->firstRow() < 0) continue;
        if (o->rows() < row + o->firstRow()) continue;
        y = yo + row * o->cellH() + off;
        for (col = 0; col < o->columns(); col++) {
            sel = 0;
            if (on && col == o->curCol && row + o->firstRow() == o->curRow) sel = 1;
            f32 scale = sel ? 1.5f : 1.0f;
            void* table = o->a40;
            s = fn_8022B6DC(table, col, (s16)(row + o->firstRow()));
            if (*s == '\t') continue;
            int xo = (o->cellW() - fn_800CABA0(s, -1, 1.0f)) >> 1;
            s16 x = xo + col * o->cellW();
            f32 dx = 0.0f, dy = 0.0f;
            if (sel) {
                int n = fn_800CA3DC(s, -1, 1.0f);
                dx = 0.5f * (n - fn_800CA3DC(s, -1, scale));
                n = fn_800CB0FC(-1, 1.0f);
                dy = 0.5f * (n - fn_800CB0FC(-1, scale));
            }
            fn_800CB3A8(x + dx, y + dy, 1, 0, 0, s, scale, 0.0f);
        }
    }
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E164();
}
}
