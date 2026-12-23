/* fn_800FAE08: true when the unit is not standing on the centre of its map tile (guessed: isOffTile). */
#include "game/rE_800E5DE4/mapunit.h"

extern "C" {
int fn_800FAE08(MapUnit* m);

/* The position goes through accessors: they set the order the two float operands load in. */
static inline f32 TileCenter(s8 v) { return 0.5f + v; }
static inline f32 PosX(MapUnit* m) { return m->x; }
static inline f32 PosY(MapUnit* m) { return m->y; }
static inline f32 OffX(MapUnit* m) { return m->offX; }
static inline f32 OffY(MapUnit* m) { return m->offY; }

int fn_800FAE08(MapUnit* m) {
    if (TileCenter(m->mapX) != PosX(m) + OffX(m)) {
        return 1;
    }
    return TileCenter(m->mapY) != PosY(m) + OffY(m);
}
}
