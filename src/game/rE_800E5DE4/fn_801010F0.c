/* fn_801010F0: exact (round 18). Types from fn_801006F0.c. UX/UY accessor inlines give the original load schedule. */
#include "game/rE_800E5DE4/mapunit.h"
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

extern f32 fn_8001EDF8(int, f32, f32, f32, f32);
extern void fn_800F3B50(MapUnit*, f32, f32);
extern void fn_800F3F08(MapUnit*, int);
extern void fn_80083B78(void*);

/* fn_801010F0: fade a map unit out (alpha 255 to 0) while sliding its sprite back to the owner's position, 16 frames. */
static inline f32 UX(MapUnit* u) { return u->x; }
static inline f32 UY(MapUnit* u) { return u->y; }
void fn_801010F0(UProc* p) {
    int n = 0x10;
    int a;
    f32 x, y;
    p->s44.f += 1.0f;
    a = fn_8001EDF8(2, 255.0f, 0.0f, (f32)n, p->s44.f);
    x = fn_8001EDF8(2, p->s38.f, UX(p->unit), (f32)n, p->s44.f);
    y = fn_8001EDF8(2, p->s3C.f, UY(p->unit), (f32)n, p->s44.f);
    fn_800F3B50(p->s34.m, x, y);
    fn_800F3F08(p->s34.m, a);
    if (p->s44.f == (f32)n) {
        fn_80083B78(p);
    }
}
