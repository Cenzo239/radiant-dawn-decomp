/* fn_80266024: exact. The colour is passed by value and each sprite draw is its own inline (that gives the four
 * colour stack slots); every saved value is a function-level local in the order the original colours them
 * (i r27, j r26 ... tile r20, tex r19, then the logo's tex2, h2, w2). The next tile comes from an inline with the
 * `n = 2; if (t == 2) n = 3;` shape: `t == 2 ? 3 : 2` compiles to cntlzw. */
/* Dictionary relation chart: tiled background */
#include "game/rN_8025EEF0/dict.h"

struct GXC { u8 r, g, b, a; };

extern "C" {

void fn_801BCA5C(f32 v);
u16** fn_80006A0C(void* tex, int i);
u8* fn_800CD204(int i);
void fn_801BC88C(void* tex, int i, GXC c, int d, int e, f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h);

/* tile -1: draw `alt` instead */
static inline void drawCell(void* tex, int tile, int alt, int x, int y, int w, int h) {
    GXC c;
    u8* p = fn_800CD204(1);
    c.r = p[0];
    c.g = p[1];
    c.b = p[2];
    c.a = 0xFF;
    fn_801BC88C(tex, (u16)(tile == -1 ? alt : tile), c, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, w, h);
}

static inline void drawFull(void* tex, int id, int x, int y, u16 w, u16 h) {
    GXC c;
    u8* p = fn_800CD204(1);
    c.r = p[0];
    c.g = p[1];
    c.b = p[2];
    c.a = 0xFF;
    fn_801BC88C(tex, id, c, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, w, h);
}

/* the plain cells alternate between tiles 2 and 3 */
static inline int nextTile(int t) {
    int n = 2;
    if (t == 2) {
        n = 3;
    }
    return n;
}

void fn_80266024(void) {
    int i;
    int j;
    int px;
    int py;
    int w;
    int h;
    int t;
    int tile;
    void* tex;
    void* tex2;
    u16 h2;
    u16 w2;
    u16* d;

    for (j = 0; j < 12; j++) {
        t = 3;
        if (j % 2 != 0) {
            t = 2;
        }
        for (i = 0; i < 12; i++) {
            px = i * 0x98;
            py = j * 0x70;
            w = 0x98;
            h = 0x70;
            tile = -1;
            if (i == 0 && j == 0) {
                tile = 4;
            } else if (i == 11 && j == 11) {
                tile = 5;
                px = 0x638;
                py = 0x498;
            } else if (i == 11 && j == 10) {
                h = 0x508 - py - h;
            } else if (i == 10 && j == 11) {
                w = 0x6D0 - px - w;
            }
            tex = *(void**)lbl_804CC008->m20;
            drawCell(tex, tile, t, px, py, w, h);
            t = nextTile(t);
        }
    }
    fn_801BCA5C(-1.0f);
    tex2 = *(void**)lbl_804CC008->m20;
    d = *fn_80006A0C(tex2, 1);
    w2 = d[1];
    h2 = d[0];
    drawFull(tex2, 1, 0x408, 0x488, w2, h2);
    fn_801BCA5C(1.0f);
}

}
