/* fn_801C4F0C: unit info page: affiliation, direction, commander, bonds.
   Register colouring: the tile height is declared before the width in the Bar helpers (h takes f25, w f20), the
   labels and values are passed straight to Pair, a bond row is an inline (Bond), and the star counter is a
   function-level int shared with the inline Stars by reference (coloured with the function's own locals). */
/* Device: `volatile` on the declaration of lbl_804CB700 below is there for the generated code only. */
#include "game/rF_8017F400/drawinl.h"
#include "game/rF_8017F400/uinfo_str.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on
extern "C" {
typedef struct C4 { union { u32 v; struct { u8 r, g, b, a; } c; } u; } C4;
struct C5 { union { u32 v; struct { u8 r, g, b, a; } c; } u; C5(u32 x) { u.v = x; } C5(u32 x, u8 a) { u.v = x; u.c.a = a; } };
extern void fn_80080940(C5, C5, C5, C5);
extern void* fn_800E48AC(void*, f32, f32, f32);
extern void fn_801BE4E4(u8*);
extern void fn_801BFB58(u8*);
extern const char* fn_800CF3A4(void);
extern const char* fn_800CEC24(void);
extern const char* fn_800CEDD4(void);
extern const char* fn_800CF470(void);
extern const char* fn_800CEB4C(void);

typedef struct RNode { u8 pad[0x64]; GXColor2 col; } RNode;
typedef struct RMdl { u8 pad[0x30]; RNode* n; } RMdl;
typedef struct Rect16s { s16 x, y, w, h; } Rect16s;
extern u8 lbl_803C8E80[];
extern s8 lbl_804CB9D8;
extern Rect16s lbl_804CB9E0;
extern void* fn_80030CF4(void*);
extern void** fn_80030CBC(void*);
extern int fn_8012BA20(void*, void*);
extern void fn_801BE28C(void* p, void* arg);
extern void fn_8007E74C(void*, Rect16s*);
extern void fn_8007E7B4(void);
extern void fn_800C4DDC(int, int, int, void*);
extern void fn_80106F98(f32*, f32);
extern f32 fn_80127868(void*);
extern const char* fn_80118C44(void*);
extern const char* fn_80118F00(void*);
extern u32 fn_80126B0C(void*);
extern int fn_801237EC(void*);
extern u32 fn_801107C0(void*, void*);
extern u32 fn_801107A0(void*, void*);
extern void fn_801BF50C(const char* name, int a, int b, int mode, f32 x, f32 y);
extern void fn_801BF80C(const char* name, void* p, f32 x, f32 y);
void fn_801BF50C(const char* name, int a, int b, int mode, f32 x, f32 y);
extern void fn_801BF80C(const char* name, void* p, f32 x, f32 y);
static inline void TileC(int tile, GXColor2 c, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)fn_80006A0C(lbl_804CB588, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    DrawC(lbl_804CB588, tile, c, fl, x, y, w * sc, h * sc);
}
static inline void MdlCol(RMdl* m, GXColor2 c) { m->n->col = c; }
static inline void TextW(f32 x, f32 y, int col, const char* s) {
    TextCol(s, x, y, col);
}
static inline BOOL Chk(void* b) {
    BOOL r = 0;
    if (*fn_80030CBC(b) != 0 && fn_8012BA20(b, *fn_80030CBC(b)) != 0) r = 1;
    return r;
}
#define CX(s, cx) ((cx) - fn_800CA3DC(s, -1, 1.0f) / 2)


class IconFont {
public:
    u8 pad[0x44];
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void draw(int x, int y, int id);
};
extern u8 lbl_803E7290[];
static inline BOOL IconIf(u16* p, u32 m, int id, f32 x, f32 y) {
    if (*p & m) {
        ((IconFont*)lbl_803E7290)->draw((int)x, (int)y, id);
        return 1;
    }
    return 0;
}

extern void fn_801BD780(u8 a, f32 x, f32 y, f32 w, f32 h, f32 s);
extern void fn_801C0220(u8*);
extern void fn_801C0E94(u8*);
extern void fn_801C13D0(u8*);
extern void fn_801C25D8(u8*);
extern void fn_801C2ED8(u8*);
extern void fn_801C336C(u8*);
extern void fn_801C4268(u8*);
extern void fn_801C4F0C(u8*);
extern void fn_801C5874(u8*);
extern void* fn_8012E3A4(void*);
extern int fn_8012E9B4(void*, void*);
extern u32 fn_8012E8BC(void*, int);

extern void* fn_8011B77C(void*, void*);
extern void* lbl_804CA4EC;
extern int fn_8012386C(void*);
extern int fn_80123998(void*);
extern int fn_80123AC4(void*);
extern int fn_80123BF0(void*);
extern int fn_80123D1C(void*);
extern int fn_80123DC4(void*);
extern int fn_80123EF0(void*);
extern int fn_80122770(void*);
extern int fn_80122880(void*);
extern int fn_80122990(void*);
extern int fn_80122AA0(void*);
extern int fn_80122BB0(void*);
extern int fn_80122C20(void*);
extern int fn_80122D30(void*);
extern int fn_801224BC(void*);
extern int fn_8012250C(void*);
extern int fn_8012255C(void*);
extern int fn_801225AC(void*);
extern int fn_801225FC(void*);
extern int fn_8012264C(void*);
extern int fn_8012269C(void*);
extern void fn_801C0638(const char* name, s8 a, s8 b, s8 c, s8 e, void* p, f32 x, f32 y);
extern void fn_801BD420(int v, int plus, f32 x, f32 y);
#define UF(o) (*(s8*)(*(u8**)(u + 0xF0) + (o)))

static inline void GaugeBg(f32 x, f32 y, f32 w) {
    Tile1(1, 0xFF, 0xF, 0, x, y, 1.0f);
    Tile1(1, 0xFF, 0x10, 0, 66.0f + x, y, 1.0f);
    Sprite3(1, 0xFF, 0x11, 0, 67.0f + x, y, w, 8.0f);
    Tile(1, 0xFF, 0x12, 0, 67.0f + x + w, y, 1.0f);
}

extern int fn_8028DB44(int);
extern int fn_8017F990(int, int);
extern double fn_80295940(double);
extern u32 strlen(const char*);
static inline void Digit(void* arch, GXColor2 c, int fl, s16 x, s16 y, s16 u, s16 v) {
    fn_801BC88C(arch, 0x22, c, fl, 0, x, y, x + 0xD, y + 0x14, u, v, 0xD + u, v + 0x14);
}

extern int fn_8012401C(void*);
extern int fn_80124144(void*);
extern int fn_80122E40(void*);
extern int fn_8012408C(void*);
extern int fn_801196F0(u8);
extern const char* fn_80119640(u8);
extern char* fn_800D0864_(const char*);
typedef struct UFl { u16 a : 3; u16 b : 3; u16 c : 3; u16 d : 3; u16 e : 3; u16 f : 1; } UFl;
#define ICONS ((IconFont*)lbl_803E7290)
static inline void Label(f32 x, f32 y, const char* key) {
    fn_800CB3A8(1.0f, 0.0f, 8.0f + x, y, 9, 1, 0, fn_800D0864(key));
}
static inline void IcoIf(u8* cl, u32 m, int id, f32& px, f32 cy) {
    if (*(u16*)(cl + 0xEE) & m) {
        ICONS->draw((int)px, (int)(1.0f + cy), id);
        px += 32.0f;
    }
}
static inline void Affin(f32 x, f32 y, int icon, const char* key, int n, char* b) {
    ICONS->draw((int)x, (int)(1.0f + y), icon);
    FontReset();
    fn_80290DDC(b, "%s %d", fn_800D0864(key), n);
    fn_800CB3A8(1.0f, 0.0f, 30.0f + x, y, 1, 1, 0, b);
}
static inline s8 GetW(u8* u) { s8 w = *(s8*)(u + 0x118); if (w == -1) return *(s8*)(*(u8**)(u + 0xEC) + 0xE1); return w; }

extern void* fn_8012B120(void*, void*);
extern void fn_80107C80(void*, void*, int, int);

extern void* lbl_804CA4E8;
extern int fn_801284C4(void*);

extern void fn_801BE4E4(u8* d);

extern void fn_801BFB58(u8* d);

extern void fn_801C0638(const char* name, s8 a, s8 b, s8 c, s8 e, void* p, f32 x, f32 y);

extern void fn_801BD420(int v, int plus, f32 x, f32 y);

extern void fn_801C13D0(u8* d);

extern u8 lbl_803E7290[];
extern int fn_8012C250(void*, u8);
extern char* fn_801113DC(s16);
extern int fn_80111488(s16);
extern int fn_80111230(s16);
extern u8 fn_800CEABC(u8);
extern const char* fn_8010FECC(u8, int);

static inline int GetC(char* buf, char* name, u8* unit, int i) {
    int r = 1;
    if (fn_80291188(name, "-") == 0) {
        strcpy(buf, "--");
        return 1;
    }
    strcpy(buf, name);
    {
    s16 m = *(s16*)(*(u8**)(unit + 0xF0) + (u8)i * 2 + 0xD0);
    s16 q = fn_8012C250(unit, (u8)i);
    if (m == q) r = 0x27;
    return r;
    }
}
extern void fn_801C2828(u8* o, int i, f32 x, f32 y);

typedef struct Rn { u8 pad[0x10]; u8 a; } Rn;
typedef struct Rm { u8 pad[0x30]; Rn* n; } Rm;
extern void* fn_80127B68(void*);
extern const char* fn_80127B28(void*);
extern const char* fn_80118C44(void*);
extern int fn_80112F64(void*);
extern void* fn_80112FFC(void*, int);
extern int fn_8012CE54(void*);
extern void fn_80106F98(f32*, f32);
extern f32 fn_80127868(void*);
extern f32 fn_801071C4(void*, s16);
extern void fn_801BE154(const GXColor2&, f32, f32, f32, f32);
extern int lbl_804CB9EC;

static inline void Pair(const char* label, const char* val, f32 x, f32 y) {
    SetScale(-1.0f);
    if (label != 0) fn_800CB3A8(1.0f, 0.0f, 6.0f + x, y, 9, 1, 0, fn_800D0864(label));
    if (val != 0) fn_800CB3A8(1.0f, 0.0f, 110.0f + x, y, 1, 1, 0, fn_800D0864(val));
    SetScale(1.0f);
}
extern void fn_801C4F0C(u8* d);

static inline u8 IsTwo(int i) { return i == 2; }
extern void fn_801C5874(u8* d);

extern volatile u32 lbl_804CB700;
extern u8 lbl_803C8E80[];
extern void fn_8002FC64(void*, void*, int);
extern s8 fn_80112CD4(void*, int);
#pragma push
static inline void Row(const char* lab, const char* key, int v, f32 x, f32 y) {
    char buf[0x10];
    int col;
    fn_800CB3A8(1.0f, 0.0f, x, y, 1, 1, 0, fn_800D0864(lab));
    fn_800CB3A8(1.0f, 0.0f, 107.0f + x, y, 9, 1, 0, fn_800D0864(key));
    if (v > 0) {
        fn_80290DDC(buf, "+%d", v);
        col = 4;
    } else {
        fn_80290DDC(buf, "%d", v);
        col = 1;
    }
    fn_800CB3A8(1.0f, 0.0f, 172.0f + x - fn_800CA3DC(buf, -1, 1.0f) / 2, y, col, 1, 0, buf);
}
#pragma pop
typedef struct Mods { u32 a; s8 v[6]; u8 pad[6]; } Mods;

extern void* fn_80127A90(void*);
extern int fn_8011B8A4(void*);
extern void fn_801C3AB4(void*, f32, f32, f32);
extern const char* fn_8011A054(void*);
extern u8 lbl_803E7290[];
extern u8 lbl_803E72D8[];
typedef struct Sl { u8* p; u8 x4; u8 x5; } Sl;
extern void fn_801C336C(u8* d);

static inline u8 GetC5(s16 m,s16 q) { u8 r=1; if (m==q) r=0x27; return r;}
static inline void GetC3v(char* buf, char* name, u8* unit, int i, int& col) {
    if (fn_80291188(name, "-") == 0) { strcpy(buf, "--"); col=1; return; }
    strcpy(buf, name);
    { s16 m = *(s16*)(*(u8**)(unit + 0xF0) + (u8)i * 2 + 0xD0);
    s16 q = fn_8012C250(unit, (u8)i);
    col=GetC5(m,q);
    }}

static inline void TileGH(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)fn_80006A0C(lbl_804CB588, tile);
    f32 h; f32 w;
    w = (*t)->x2;
    h = (*t)->x0;
    Sprite3(col, alpha, tile, fl, x, y, w * sc, h * sc);
}
static inline void TileFH(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)fn_80006A0C(lbl_804CB588, tile);
    f32 h; f32 w;
    w = (*t)->x2;
    h = (*t)->x0;
    Sprite2(col, alpha, tile, fl, x, y, w * sc, h * sc);
}
static inline void BarH(u8 a, f32 x, f32 y, f32 w, int tile) {
    TileGH(1, a, tile, 0, x, y, 1.0f);
    SpriteW(1, a, tile + 1, 0, 3.0f + x, y, w, 8.0f);
    TileFH(1, a, tile + 2, 0, 3.0f + x + w, y, 1.0f);
}
static inline void Stars(char* buf, int n, int& j) {
    strcpy(buf, "");
    for (j = 0; j < n; j++) fn_80291110(buf, "\x81""\x9A"" ");
}
static inline const char* Bond(u8* u, int j, int n, f32 lx, f32 ly) {
    const char* v2;
    const char* lab2;
        lab2 = 0;
        if (j == 0) lab2 = "MD_BOND";
        if (n >= j + 1) {
            void* e = fn_80112FFC(u, j);
            if (fn_8012CE54(*(void**)e) != 0) v2 = fn_80118C44(e); else v2 = 0;
        } else {
            v2 = 0;
        }
        Pair(lab2, v2, lx, ly);
        return v2;
}
void fn_801C4F0C(u8* d) {
    void* cl;
    const char* v2;
    int k;
    int n;
    int n2;
    u8* u;
    int i;
    int j;
    int j2;
    f32 q;
    f32 lx;
    f32 ly;
    f32 x;
    f32 y;
    char buf[0x40];
    x = *(f32*)(d + 0x24);
    y = *(f32*)(d + 0x28);
    u = *(u8**)(d + 0x44);
    SetScale(-1.0f);
    Hdr(0x21, 160.0f + x, 12.0f + y);
    lx = 26.0f + x;
    ly = 30.0f + y;
    cl = fn_80127B68(u);
    q = 269.0f;
    for (i = 0, k = 0; i < 7; i++, k += 0x1C) {
        BarH(0xA0, lx, 18.0f + ly + k, q, 9);
    }
    FontReset();
    Pair("MD_BELONG", fn_80127B28(u), lx, ly);
    ly += 28.0f;
    Stars(buf, *(s8*)(*(u8**)(u + 0xEC) + 0x21), j);
    Pair("MD_DIRECTION", buf, lx, ly);
    ly += 28.0f;
    Pair("MD_COMMANDER", cl != 0 ? fn_80118C44(*(void**)((u8*)cl + 0xEC)) : 0, lx, ly);
    ly += 28.0f;
    n2 = fn_80112F64(u);
    for (j2 = 0; j2 < 4; j2++) {
        v2 = Bond(u, j2, n2, lx, ly);
        if (v2 != 0) ly += 28.0f;
    }
}
}
