/* fn_800D363C: exact. Draws a layout window and, on wide screens, the two side fences.
 * Lever for the stack order: the two fence colours come from inlines returning by value, so the colour objects
 * sit one inline down, below the by-value colour arguments of the two fn_80080940 calls. */
#include "game/rK_800CF8BC/types.h"

struct Color {
    u8 r, g, b, a;
};

struct Layout {
    u8 pad0[6];
    u16 z; /* 0x06 */
    u8 pad8[7];
    u8 bF; /* 0x0F */
};

struct WinProc {
    u8 proc[0x30];
    Layout* l; /* 0x30 */
    u8 pad34[8];
    f32 cur;     /* 0x3C */
    f32 x;       /* 0x40 */
    f32 y;       /* 0x44 */
    f32 z;       /* 0x48 */
    f32 w;       /* 0x4C */
    f32 h;       /* 0x50 */
    f32 sx;      /* 0x54 */
    f32 sy;      /* 0x58 */
    f32 rot;     /* 0x5C */
    void* fence; /* 0x60 */
    u8 alpha;    /* 0x64 */
    u8 b65;      /* 0x65 */
};

extern "C" {
void fn_8007E154();
void fn_8007E164();
void fn_8007E374(void*, int, int);
void fn_8007E4E4(f32, f32, f32, f32);
void fn_8007E5C0(f32, f32, f32, f32, f32, f32, f32, f32);
void fn_8007E7DC(int);
void fn_8007E7E8(int);
void fn_8007E84C(int);
void fn_800800D4(int);
void fn_80080308();
void fn_80080388(f32, f32, f32, f32);
void fn_800803C8(f32, f32, f32, f32);
void fn_80080494();
void fn_80080578(int);
void fn_80080940(Color, Color, Color, Color);
void fn_800D3218(Layout*, f32);
void fn_800D363C(WinProc* p);
}

static inline Color White() {
    Color c = {0xFF, 0xFF, 0xFF, 0xFF};
    return c;
}

static inline Color ClearWhite() {
    Color c = {0xFF, 0xFF, 0xFF, 0x00};
    return c;
}

void fn_800D363C(WinProc* p) {
    f32 z = p->z + p->l->z;
    fn_8007E154();
    fn_8007E5C0(p->x, p->y, z, p->w, p->h, p->sx, p->sy, p->rot);
    switch (p->l->bF & 7) {
    case 1:
        fn_8007E84C(1);
        break;
    case 2:
        fn_8007E84C(2);
        break;
    case 4:
        fn_8007E84C(3);
        break;
    case 3:
        break;
    }
    fn_8007E7DC(p->alpha);
    fn_8007E7E8(p->b65);
    fn_8007E164();
    fn_800D3218(p->l, p->cur);
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E7E8(0x80);
    fn_8007E164();
    if (p->fence) {
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, 20.0f, 1.0f);
        fn_8007E7DC(p->alpha);
        fn_8007E374(p->fence, 0, 0x11);
        fn_8007E164();

        Color c0 = White();
        Color c1 = ClearWhite();
        fn_800800D4(1);
        fn_80080388(0.0f, 0.0f, 72.0f, 448.0f);
        fn_800803C8(0.0f, 0.0f, 72.0f, 448.0f);
        fn_80080308();
        fn_800800D4(3);
        fn_80080388(72.0f, 0.0f, 20.0f, 448.0f);
        fn_800803C8(72.0f, 0.0f, 20.0f, 448.0f);
        fn_80080578(0);
        fn_80080940(c0, c1, c0, c1);
        fn_80080308();
        fn_800800D4(3);
        fn_80080388(516.0f, 0.0f, 20.0f, 448.0f);
        fn_800803C8(72.0f, 0.0f, 20.0f, 448.0f);
        fn_80080494();
        fn_80080578(0);
        fn_80080940(c1, c0, c1, c0);
        fn_80080308();
        fn_800800D4(1);
        fn_80080388(536.0f, 0.0f, 72.0f, 448.0f);
        fn_800803C8(0.0f, 0.0f, 72.0f, 448.0f);
        fn_80080494();
        fn_80080308();

        fn_8007E154();
        fn_8007E7DC(0xFF);
        fn_8007E7E8(0x80);
        fn_8007E164();
    }
}
