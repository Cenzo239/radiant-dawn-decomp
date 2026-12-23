/* fn_801626D4: AI, target filter functor (names guessed): `v` passes if it is on the wanted side and is either the
 * unit that the last AI action of the filter's owner aimed at, or stands within `range` tiles of that action's target.
 * What makes it match: the position is read through an accessor that returns a reference and through its own
 * GetX/GetY, inside an ABS macro that evaluates its argument more than once, so the raw bytes keep registers of
 * their own; and both tests are plain && and || values instead of flags set by hand. */
#include "game/rM_8014C9F8/ai.h"

#define ABS(a) ((a) < 0 ? -(a) : (a))

struct Pos {
    s8 x;
    s8 y;
    s8 GetX() const { return x; }
    s8 GetY() const { return y; }
};

/* A unit seen from the copy of its last AI action (fn_80129170 fills it from lbl_803CA870, fn_80129160 clears it). */
struct LastAction {
    u8 pad0[0x3C4];
    Unit* target;                                    /* 0x3C4 */
    u8 pad3C8[0x3CE - 0x3C8];
    Pos targetPos;                                   /* 0x3CE */
    const Pos& GetTargetPos() const { return targetPos; }
};

struct RangeFilter {
    void* vt;
    Unit* unit;  /* 0x4 */
    int range;   /* 0x8 */
    u8 side;     /* 0xC */
};

extern "C" {
extern int fn_8010E398(void*, void*); /* 0 same team, 1 hostile, 2 neutral */

static inline BOOL IsOnSide(Unit* u, u8 side, Unit* v) {
    BOOL r = 0;
    switch (side) {
    case 0:
        r = (u8)fn_8010E398(u->team, v->team) == 0;
        break;
    case 1:
        r = (u8)fn_8010E398(u->team, v->team) == 1;
        break;
    case 2:
        r = (u8)fn_8010E398(u->team, v->team) == 2;
        break;
    case 3:
        r = 1;
        break;
    }
    return r;
}

static inline int Distance(const LastAction* a, s8 x, s8 y) {
    return ABS(a->GetTargetPos().GetX() - x) + ABS(a->GetTargetPos().GetY() - y);
}

static inline BOOL IsNearTarget(const RangeFilter* f, Unit* v) {
    const LastAction* a = (const LastAction*)f->unit;
    return v == a->target || Distance(a, v->x, v->y) <= f->range;
}

BOOL fn_801626D4(const RangeFilter* f, Unit* v) {
    return IsOnSide(f->unit, f->side, v) && IsNearTarget(f, v);
}
}
