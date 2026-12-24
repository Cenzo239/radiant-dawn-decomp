/* fn_801662AC: AI: mark the tiles along a path in grid `k` of the map with `v`. The path is a string of digits, the
 * direction keys of a numeric keypad: 4 left, 6 right, 8 up, 2 down (names guessed). */
#include "game/rQ_80163178/common.h"

extern "C" void fn_80114888(Map*, int); /* make a grid the current one */

static inline BOOL MapOutXY(Map* m, int x, int y) {
    BOOL r = 0;
    if (x < m->x0 || m->x1 - 1 < x || y < m->y0 || m->y1 - 1 < y) {
        r = 1;
    }
    return r;
}

extern "C" void fn_801662AC(int x, int y, u8* s, int k, u16 v) {
    Map* m = &lbl_803EC898;
    fn_80114888(m, k);
    m->cur[(s8)x + (s8)y * 0x40] = v;
    for (; *s; s++) {
        BOOL out;
        switch (*s) {
        case '4': x--; break;
        case '6': x++; break;
        case '8': y--; break;
        case '2': y++; break;
        }
        out = MapOutXY(&lbl_803EC898, x, y);
        if (!out) {
            m->cur[(s8)x + (s8)y * 0x40] = v;
        }
    }
}
