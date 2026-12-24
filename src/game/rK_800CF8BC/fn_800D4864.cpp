/* fn_800D4864: menu cursor bar (round m25b). The zero colour comes from a tiny inline returning a Color, so it is built at argument evaluation, after the constant colour copies (r0, not a saved register). */
#include "game/rK_800CF8BC/menucore.h"

#pragma use_lmw_stmw on

struct Color {
    u8 r, g, b, a;
};

static const Color k1a = {0xC8, 0, 0, 0xFF};
static const Color k1b = {0xC8, 0, 0, 0xFF};

extern "C" {
ItemProc* fn_80085EF8(u8);
void fn_8007E154();
void fn_8007E164();
void fn_8007E174(void*, int);
void fn_8007E4E4(f32, f32, f32, f32);
void fn_800800D4(int);
void fn_80080388(f32, f32, f32, f32);
void fn_80080578(int);
void fn_80080940(Color, Color, Color, Color);
void fn_80080308();

static inline ItemProc* Cur(MenuProc* p) { return fn_80085EF8(p->items[p->cur]); }

static inline Color zc() { Color z; *(u32*)&z = 0; return z; }
void fn_800D4864(MenuDef*, MenuProc* p) {
    s16 y = Cur(p)->y;
    if (p->curY < 0) {
        p->curY = y;
    } else {
        p->curY = (p->curY + y) / 2;
    }
    fn_8007E154();
    fn_8007E4E4(p->x, p->y, p->def->v70() - 1.0f, 1.0f);
    fn_8007E174(0, 0x12);
    fn_8007E164();
    fn_800800D4(3);
    {
        f32 h = (s16)p->def->v5C();
        fn_80080388(0.0f, p->curY, p->w, h);
    }
    fn_80080578(0);
    fn_80080940(zc(), zc(), k1a, k1b);
    fn_80080308();
}
}
