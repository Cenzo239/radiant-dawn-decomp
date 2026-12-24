/* The icon sheets of the texts: the methods of TextIcons (textfont.h). loadTexture, fn_800C986C, is still in
 * fn_800B5D14.cpp. At the end, the preload of the system font. */
#include "game/rG_800A3D88/textfont.h"

extern "C" {

struct TexSize { u16 h, w; };
struct TexInfo { TexSize* size; void* palette; };
TexInfo* fn_80006A0C(void* file, int texture); /* TPLGet */

/* The GX state behind a cache of its last values */
void fn_80021CB4(int stage, int coord, int map, int color);                      /* GXSetTevOrder */
void fn_80021D18(int stage, int op, int bias, int scale, int clamp, int out);    /* GXSetTevColorOp */
void fn_80021D9C(int stage, int op, int bias, int scale, int clamp, int out);    /* GXSetTevAlphaOp */
void fn_80021E20(int stage, int a, int b, int c, int d);                         /* GXSetTevColorIn */
void fn_80021E8C(int stage, int a, int b, int c, int d);                         /* GXSetTevAlphaIn */
void fn_80021EF8(int stage, int mode);                                           /* GXSetTevOp */
void fn_80021F7C(int coord, int func, int src, int mtx);                         /* GXSetTexCoordGen */
void fn_8031292C(void* m, f32 x, f32 y, f32 z);                                  /* PSMTXScale */
void fn_80307F10(void* m, int id, int type);                                     /* GXLoadTexMtxImm */
void fn_80304314(int prim, int fmt, int n);                                      /* GXBegin */
f64 fn_80295AA4(f64, f64);                                                       /* pow */
int fn_80077C08(void*);

/* The icon's texture (map 1, matrix 0x21) times the vertex colour */
void fn_800C9770(TextIcons* t) {
    fn_80021F7C(0, 1, 4, 0x21);
    fn_80021EF8(0, 0);
    fn_80021CB4(0, 0, 1, 4);
}

/* Back to the glyphs: their texture (map 0, matrix 0x1E) gives only the alpha */
void fn_800C97C0(TextIcons* t) {
    fn_80021F7C(0, 1, 4, 0x1E);
    fn_80021E20(0, 0xF, 0xF, 0xF, 0xA);
    fn_80021D18(0, 0, 0, 0, 1, 0);
    fn_80021E8C(0, 7, 4, 5, 7);
    fn_80021D9C(0, 0, 0, 0, 1, 0);
    fn_80021CB4(0, 0, 0, 4);
}

/* Texture coordinates are in pixels */
void fn_800C9918(TextIcons* t) {
    f32 m[3][4];
    f32 y = 1.0f / (f32)t->texH();
    fn_8031292C(m, 1.0f / (f32)t->texW(), y, 1.0f);
    fn_80307F10(m, 0x21, 1);
}

static inline f32 Round(f32 v) {
    f32 d = fn_80295AA4(10.0, 0.0);
    return (f32)(int)(d * (v + 0.5f / d)) / d;
}
static inline void Pos3(f32 x, f32 y, f32 z) { *(volatile f32*)0xCC008000 = x; *(volatile f32*)0xCC008000 = y; *(volatile f32*)0xCC008000 = z; }
static inline void Col4(u8 r, u8 g, u8 b, u8 a) { *(volatile u8*)0xCC008000 = r; *(volatile u8*)0xCC008000 = g; *(volatile u8*)0xCC008000 = b; *(volatile u8*)0xCC008000 = a; }
static inline void Tex2(f32 u, f32 v) { *(volatile f32*)0xCC008000 = u; *(volatile f32*)0xCC008000 = v; }

/* One cell as a quad with its left top corner at (x, y) */
void fn_800C99DC(TextIcons* t, int cell, const TextRgba* c, f32 x, f32 y, f32 z) {
    if (cell >= 0) {
        x = Round(x);
        y = Round(y);
        f32 u = (cell % t->columns()) * t->cellW();
        f32 v = (cell / t->columns()) * t->cellH();
        f32 tw = t->cellW();
        f32 th = t->cellH();
        f32 w = t->drawW();
        f32 h = t->drawH();
        fn_80304314(0x80, 0, 4);
        Pos3(x, y, z);
        Col4(c->r, c->g, c->b, c->a);
        Tex2(u, v);
        Pos3(x + w, y, z);
        Col4(c->r, c->g, c->b, c->a);
        Tex2(u + tw, v);
        Pos3(x + w, y + h, z);
        Col4(c->r, c->g, c->b, c->a);
        Tex2(u + tw, v + th);
        Pos3(x, y + h, z);
        Col4(c->r, c->g, c->b, c->a);
        Tex2(u, v + th);
    }
}

int fn_800C9D58(TextIcons* t) { return 0; }
int fn_800C9D60(TextIcons* t) { return 0; }
int fn_800C9D68(TextIcons* t) { return fn_80006A0C(t->file.p, t->texture())->size->w; }
int fn_800C9DB4(TextIcons* t) { return fn_80006A0C(t->file.p, t->texture())->size->h; }
int fn_800C9E00(TextIcons* t) {
    int w = t->cellW();
    return t->texW() / w;
}
int fn_800C9E5C(TextIcons* t) {
    int h = t->cellH();
    return t->texH() / h;
}

/* Starts the read of the system font */
void fn_800C9EB8() {
    fn_80077C08(0);
}

}
