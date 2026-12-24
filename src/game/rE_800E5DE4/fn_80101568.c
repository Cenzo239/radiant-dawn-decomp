/* fn_80101568: exact (round 18). Types from fn_801006F0.c; same shape as fn_80101268. */
#include "game/rE_800E5DE4/mapunit.h"
#include "game/rE_800E5DE4/mapanim.h"
#pragma auto_inline off

typedef union PSlot {
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    void* p;
    MapUnit* m;
} PSlot;

typedef struct UProc {
    u8 pad0[0x30];
    MapUnit* unit; /* 0x30 */
    PSlot s34;     /* 0x34 */
    PSlot s38;     /* 0x38 */
    PSlot s3C;     /* 0x3C */
    PSlot s40;     /* 0x40 */
    PSlot s44;     /* 0x44 */
    PSlot s48;     /* 0x48 */
    PSlot s4C;     /* 0x4C */
    PSlot s50;     /* 0x50 */
} UProc;

extern f32 fn_800FB100(MapUnit*, f32, f32);
extern void fn_800F3B50(MapUnit*, f32, f32);
extern void fn_800F3F08(MapUnit*, int);

/* fn_80101568: start of the "appear at another unit" slide: remember the owner's position, take the target
   unit's position as the goal, turn the owner towards it and face the sprite the same way, alpha 0. */
void fn_80101568(UProc* p) {
    MapUnit* u;
    p->s50.f = 0.0f;
    u = p->unit;
    p->s3C.f = u->x;
    p->s40.f = u->y;
    fn_800F3B50(p->s34.m, p->s3C.f, p->s40.f);
    p->s48.f = p->s38.m->x;
    p->s4C.f = p->s38.m->y;
    u = p->unit;
    {
    int y = p->s4C.f;
    int x = p->s48.f;
    fn_80102E10(u, 0x10, 0, (f32)(int)fn_800FB100(u, 0.5f + (f32)x, 0.5f + (f32)y), p);
    }
    p->s34.m->angle = 64.0f * fn_800FB100(p->s34.m, p->s48.f, p->s4C.f);
    fn_800F3F08(p->s34.m, 0);
}
