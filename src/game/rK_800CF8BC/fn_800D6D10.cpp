/* fn_800D6D10: exact. Draws the fading ring area: every map square within Manhattan distance `r` of the centre
 * that is on the map (fn_80117A0C) and not flagged is tinted with the ring colour.
 * Levers: the distance as an inline taking the centre by value (keeps cx in a saved register across abs), the
 * radius as a local of the inner loop body, and fn_8001EF44 declared with its floats first (argument order). */
#include "game/rK_800CF8BC/types.h"
#include "game/rH_80112B48/map.h"

extern Map lbl_803EC898;

struct Color {
    u8 r, g, b, a;
};

struct RingProc {
    u8 proc[0x30];
    int cx;    /* 0x30 */
    int cy;    /* 0x34 */
    int r;     /* 0x38 */
    int t;     /* 0x3C */
    int d;     /* 0x40 */
    Color col; /* 0x44 */
};

extern "C" {
int abs(int);
void fn_8013E7FC();
void fn_80021BA4(int, int, int, int);
f32 fn_8001EF44(f32, f32, int, int);
int fn_80117A0C(Map*, int, int);
u8** fn_801181E8(Map*, int, int);
void fn_8013EE5C(int, int, Color);
void fn_80011838(int);
void fn_800D6D10(RingProc* p);
}

static inline int Dist(int x, int y, int cx, int cy) {
    return abs(x - cx) + abs(y - cy);
}

void fn_800D6D10(RingProc* p) {
    fn_8013E7FC();
    fn_80021BA4(1, 4, 5, 0);
    Color c = p->col;
    c.a = fn_8001EF44(0.0f, c.a, p->d, p->t);
    int y;
    int x;
    for (y = p->cy - p->r; y <= p->cy + p->r; y++) {
        for (x = p->cx - p->r; x <= p->cx + p->r; x++) {
            int r = p->r;
            if (Dist(x, y, p->cx, p->cy) <= r) {
                if (fn_80117A0C(&lbl_803EC898, (s8)x, (s8)y) == 0 &&
                    !(fn_801181E8(&lbl_803EC898, (s8)x, (s8)y)[2][7] & 1)) {
                    fn_8013EE5C(x, y, c);
                }
            }
        }
    }
    fn_80011838(-1);
}
