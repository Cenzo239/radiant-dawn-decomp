/* fn_801629B4: AI, target filter functor (names guessed): `v` passes if it is on the wanted side, its name is NOT in
 * the filter's NULL-terminated list, and it is either the unit that the last AI action of the filter's owner aimed at
 * or stands within `range` tiles of that action's target. fn_8016281C is the same filter without the negation.
 * What makes it match: `range` is an int (a u32 gives another <= sequence), and the distance reads the target's
 * position as fn_801626D4 does (an accessor that returns a reference, then GetX/GetY, inside an ABS macro that
 * evaluates its argument more than once), but with dx computed before dy. */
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

struct NameRangeFilter {
    void* vt;
    Unit* unit;    /* 0x4 */
    char** names;  /* 0x8 */
    int range;     /* 0xC */
    u8 side;       /* 0x10 */
};

extern "C" {
extern int fn_8010E398(void*, void*); /* 0 same team, 1 hostile, 2 neutral */
extern int fn_80291188(const char*, const char*); /* strcmp */

static inline BOOL IsOnSide(u8 side, Unit* u, Unit* v) {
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

static inline u32 IsSameName(const char* a, const char* b) {
    return fn_80291188(a, b) == 0;
}

static inline u32 IsNameIn(const char* name, char** names) {
    u32 r = 0;
    while (*names != NULL) {
        r = IsSameName(*names++, name);
        if (r == 1) {
            break;
        }
    }
    return r;
}

static inline int Distance(const LastAction* a, s8 x, s8 y) {
    int dx = ABS(a->GetTargetPos().GetX() - x);
    int dy = ABS(a->GetTargetPos().GetY() - y);
    return dx + dy;
}

static inline BOOL IsNearTarget(const NameRangeFilter* f, Unit* v) {
    const LastAction* a = (const LastAction*)f->unit;
    BOOL r = v == a->target;
    if (r == 0) {
        r = Distance(a, v->x, v->y) <= f->range;
    }
    return r;
}

BOOL fn_801629B4(const NameRangeFilter* f, Unit* v) {
    BOOL r = IsOnSide(f->side, f->unit, v);
    if (r != 0) {
        r = IsNameIn(*(char**)v->person, f->names) == 0;
    }
    if (r != 0) {
        r = IsNearTarget(f, v);
    }
    return r;
}
}
