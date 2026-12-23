/* fn_80117A84 (0x3AC): rebuild grid g7: the tiles in range of the units with flag 0x800, with an outline.
 * Proposed name (inferred): Map_UpdateRangeOutline.
 * 1. For each such unit, fn_80067168 is called and the tiles with 0 in the 0xF18E grid and a nonzero g4
 *    get 0x2000.
 * 2. A marked tile also gets one bit per neighbour that exists and isn't marked (0x80 y - 1, 0x40 y + 1,
 *    0x20 x + 1, 0x10 x - 1).
 * 3. In modes 1 and 2 of lbl_804CB830 the tiles with 0 in ter[2] are cleared (fog of war, inferred).
 * The loop variables are real s8 (`y--` is not extended again, each use is). The side bits and the code
 * are declared before y and x and assigned with if/else: that gives them the original's registers. */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_804CB830;

extern u32 OSGetTick(void);
extern void fn_80114B44(Map*, int, int);
extern void fn_8010E41C(u8*, int);
extern void fn_80067168(Unit*);

/* map.h has 0xF18E as a u16 grid; its first 0x1000 bytes are read here as one s8 per tile. */
struct MapReach {
    u8 pad0[0xF18E];
    s8 reach[0x1000];
};

static inline BOOL IsFog(void) {
    return lbl_804CB830 == 1 || lbl_804CB830 == 2;
}

static inline u8 IsUnmarked(Map* m, s8 x, s8 y) {
    return (m->g7[x + y * 0x40] & 0x2000) ? 0 : 1;
}

void fn_80117A84(Map* m) {
    u8 sides[0x18];
    int i;
    OSGetTick();
    fn_80114B44(m, 10, 0);
    fn_8010E41C(sides, 1);
    for (i = 1; i <= 0xfe; i++) {
        Unit* u = UnitGet(i);
        if (u->person && sides[u->team[8]] && (u->flags10C & 0x800) && !(u->flags10C & 0x10000dc)) {
            s8 y;
            fn_80067168(u);
            for (y = m->h - 1; y >= 0; y--) {
                s8 x;
                for (x = m->w - 1; x >= 0; x--) {
                    if (((MapReach*)m)->reach[x + y * 0x40] == 0 && m->g4[x + y * 0x40] != 0) {
                        m->g7[x + y * 0x40] |= 0x2000;
                    }
                }
            }
        }
    }
    {
        u8 up, down, left, right;
        u16 code;
        s8 y, x;
        for (y = m->h - 1; y >= 0; y--) {
            for (x = m->w - 1; x >= 0; x--) {
                u16 v = m->g7[x + y * 0x40];
                if (v) {
                    int marked;
                    code = (v >> 13) & 1;
                    marked = code;
                    if (y == 0) up = 0; else up = IsUnmarked(m, x, y - 1);
                    if (y == m->h - 1) down = 0; else down = IsUnmarked(m, x, y + 1);
                    if (x == 0) left = 0; else left = IsUnmarked(m, x - 1, y);
                    if (x == m->w - 1) right = 0; else right = IsUnmarked(m, x + 1, y);
                    code <<= 5;
                    if (marked) {
                        code <<= 1;
                        code |= up;
                        code <<= 1;
                        code |= down;
                        code <<= 1;
                        code |= right;
                        code <<= 1;
                        code |= left;
                    } else {
                        code <<= 4;
                    }
                    m->g7[x + y * 0x40] = code << 4;
                }
            }
        }
    }
    if (IsFog()) {
        s8 y;
        for (y = m->h - 1; y >= 0; y--) {
            s8 x;
            for (x = m->w - 1; x >= 0; x--) {
                if (m->ter[2][x + y * 0x40] == 0) {
                    m->g7[x + y * 0x40] = 0;
                }
            }
        }
    }
    OSGetTick();
}

}
