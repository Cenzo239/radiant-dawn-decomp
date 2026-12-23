/*
 * fn_80116DB8: can a unit step from (x0,y0) to the orthogonally adjacent (x1,y1)?
 * 0 unless the tiles are exactly one step apart; otherwise tests the wall-flag word of the source
 * tile against the direction bit (2 = +x, 1 = -x, 4 = +y, 8 = -y). Proposed name: Map_CanStep.
 * The result goes through a small bool-holding class: that keeps the second bool conversion
 * (neg/or/srwi twice) that a plain bool return folds away.
 */
#include "game/rH_80112B48/map.h"

#define ABS(a) ((a) < 0 ? -(a) : (a))

class FlagResult {
    bool v;

public:
    FlagResult(bool b) : v(b) {}
    operator bool() const { return v; }
};

extern "C" {

static inline u8 DirOf(s8 x0, s8 y0, s8 x1, s8 y1)
{
    if (x0 < x1) return 2;
    if (x0 > x1) return 1;
    if (y0 < y1) return 4;
    if (y0 > y1) return 8;
    return 0x40;
}

static inline bool Test(u16 v, u8 d)
{
    return (v & d) != 0;
}

static inline FlagResult Pass(Map* m, s8 x, s8 y, u8 d)
{
    return FlagResult(Test(m->flags[x + y * 0x40], d));
}

BOOL fn_80116DB8(Map* m, s8 x0, s8 y0, s8 x1, s8 y1)
{
    if (ABS(x0 - x1) + ABS(y0 - y1) != 1) {
        return 0;
    }
    return Pass(m, x0, y0, DirOf(x0, y0, x1, y1)) != 0;
}

}
