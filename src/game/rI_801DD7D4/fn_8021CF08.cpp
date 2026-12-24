/* fn_8021CF08: draw of a small stat box (might / hit / critical card): the localised title centred on the
   first line, then either one value line (when the fourth value is positive) or three value lines 0x1b apart.
   This is slot 0x1c of the vtable lbl_8038F7F0; the value lines are drawn by its slot 0x34 (fn_8021CDCC).
   Levers: the position and the inner width come from s16 inline getters, and the title is an inline of its
   own whose locals `cx`, `cy` are coloured before the function's `y` and `name`. With plain field reads `y`
   is over the allocator's limit of live neighbours (about 17) and is coloured right after `x`, before `o`. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
const char* fn_800D0864(const char*);
int fn_800CA3DC(f32, const char*, int);
int fn_800CB0FC(f32, int);
void fn_800CB278(int, int, int, const char*, ...);
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, u32);
extern char lbl_80371974[]; /* the unit's string pool */
}
struct St { const char* name; s8 v0, v1, v2, v3; };
class SB { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(void*); virtual int v34(s16, s16, const char*, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; u8 p40[4]; St* st;
};
static inline s16 left(SB* o) { return o->tx; }
static inline s16 top(SB* o) { return o->ty; }
static inline s16 width(SB* o) { return o->ix1 - o->ix0; }
static inline void title(SB* o, const char* name) {
    int cx = (width(o) - fn_800CA3DC(1.0f, name, -1)) >> 1;
    int cy = (0x1b - fn_800CB0FC(1.0f, -1)) >> 1;
    fn_8007E154();
    fn_8007E174(0, (u16)(o->flags | 3));
    fn_8007E164();
    fn_800CB278(cx, (s16)(cy + 2), 1, name);
}
extern "C" void fn_8021CF08(SB* o, void* c) {
    s16 x;
    s16 y;
    const char* name;
    o->v30(c);
    o->v18(c);
    x = left(o);
    y = top(o);
    name = fn_800D0864(o->st->name);
    title(o, name);
    if (o->st->v3 > 0) {
        o->v34(x, y, lbl_80371974 + 0x1a4, o->st->v3); /* "MIID_COIN" */
    } else {
        o->v34(x, y, lbl_80371974 + 0xb1, o->st->v0); /* "MP_POW" */
        y += 0x1b;
        o->v34(x, y, lbl_80371974 + 0xb8, o->st->v1); /* "MP_HIT" */
        y += 0x1b;
        o->v34(x, y, lbl_80371974 + 0xbf, o->st->v2); /* "MP_CRIT" */
    }
}
