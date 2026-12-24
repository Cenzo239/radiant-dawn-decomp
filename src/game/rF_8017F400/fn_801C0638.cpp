#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/uinfo_str.h"
#pragma pool_strings on
#pragma readonly_strings on

extern "C" {
typedef struct GXColor2 { u8 r, g, b, a; } GXColor2;
typedef struct TexH { u16 h, w; } TexH;

extern void* lbl_804CB588;
extern void* fn_80006A0C(void* arch, int tile);
extern u8* fn_800CD204(int);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E720(f32);
extern void fn_8007E174(int, int);
extern void fn_801BC88C(void* arch, int tile, GXColor2 c, int flags, u32 pal, f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 v0, f32 u1, f32 v1);
extern int fn_80291188(const char*, const char*);
extern const char* fn_800D0864(const char*);
extern void fn_800CB3A8(s16 x, s16 y, u8 c, f32 a, f32 b, int d, int e, const char* fmt, ...);
extern void fn_801BD420(int v, int blink, f32 x, f32 y);

static inline void SetScale(f32 v) { fn_8007E154(); fn_8007E720(v); fn_8007E164(); }
static inline void FontReset(void) { fn_8007E154(); fn_8007E174(0, 0x13); fn_8007E164(); }
static inline GXColor2 mk(const u8* p, u8 a) { GXColor2 c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = a; return c; }

static inline void DrawC(void* arch, int tile, GXColor2 c, u32 pal, f32 x, f32 y, f32 w, f32 h) {
    TexH** t = (TexH**)fn_80006A0C(arch, tile);
    f32 tw = (*t)->w, th = (*t)->h;
    fn_801BC88C(arch, tile, c, 0x11, pal, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
/* fn_801BD170 inlined: a tile at its own size times a scale. The colour is made in a nested inline, so that it sits
   at the same depth as the by-value copy (stack slots go breadth first by inline depth). */
static inline void Tile(int col, u8 alpha, int tile, u32 pal, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)fn_80006A0C(lbl_804CB588, tile);
    f32 w = (*t)->w;
    f32 h = (*t)->h;
    DrawC(lbl_804CB588, tile, mk(fn_800CD204(col), alpha), pal, x, y, w * sc, h * sc);
}
/* fn_801BD2EC inlined: a tile stretched to w x h */
static inline void SpriteI(int col, u8 alpha, int tile, u32 pal, f32 x, f32 y, f32 w, f32 h) {
    u8* p = fn_800CD204(col);
    GXColor2 c;
    void* arch;
    TexH** t;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = alpha;
    arch = lbl_804CB588;
    t = (TexH**)fn_80006A0C(arch, tile);
    f32 tw = (*t)->w, th = (*t)->h;
    fn_801BC88C(arch, tile, c, 0x11, pal, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void Sprite(int col, u8 alpha, int tile, u32 pal, f32 x, f32 y, f32 w, f32 h) { SpriteI(col, alpha, tile, pal, x, y, w, h); }

/* Stat row: name, base value, value, difference, and a gauge of the value over its cap. Proposed name: drawStatRow */
void fn_801C0638(const char* name, s8 a, s8 b, s8 c, s8 e, void* p, f32 x, f32 y) {
    f32 bw2, bx2, bw, by2, by;
    SetScale(-1.0f);
    by = 16.0f + y;
    bw = e * 134 / 50 - 2;
    Tile(1, 0xFF, 0xF, 0, x, by, 1.0f);
    Tile(1, 0xFF, 0x10, 0, 66.0f + x, by, 1.0f);
    Sprite(1, 0xFF, 0x11, 0, 67.0f + x, by, bw, 8.0f);
    Tile(1, 0xFF, 0x12, 0, 67.0f + x + bw, by, 1.0f);
    SetScale(-1.0f);
    if (b > 0) {
        bx2 = 67.0f + x;
        by2 = 18.0f + y;
        bw2 = b * 134 / 50 - 6;
        Tile(1, 0xFF, 0xC, 0, bx2, by2, 1.0f);
        Sprite(1, 0xFF, 0xD, 0, 3.0f + bx2, by2, bw2, 8.0f);
        Tile(1, 0xFF, 0xE, 0, 3.0f + bx2 + bw2, by2, 1.0f);
    }
    SetScale(-1.0f);
    FontReset();
    fn_800CB3A8(8.0f + x, y, 9, 1.0f, 0.0f, 1, 0, fn_800D0864(name));
    if (p != 0 && fn_80291188(name, "MP_LUCK") != 0) {
        fn_800CB3A8(84.0f + x, 5.0f + y, b >= e ? 0x27 : 1, 0.75f, 0.0f, 1, 0, "%3d >>", a);
    }
    fn_800CB3A8(134.0f + x, y, b >= e ? 0x27 : 1, 1.0f, 0.0f, 1, 0, "%3d", b);
    fn_801BD420(c - b, 0, 170.0f + x, y);
    SetScale(3.0f);
}
}
