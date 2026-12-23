/*
 * fn_800FC09C: exact. Turn time of a map unit: how many frames it takes to turn from its facing angle
 * (deg*64 at +0xC4) to `s` degrees at ten times the turn speed in its animation data, at least 4.
 *
 * Shape notes: the angle wrap is a macro over an inline accessor (one int-to-float conversion per use, but the
 * product stays a separate `fmuls`); the unit's wrapped angle is computed before the target's; the speed
 * comes from an inline returning u16; the absolute value goes through a double (`fabs; frsp`).
 */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

typedef struct CData { u8 pad[0x10]; struct S10* v10; } CData;

/* the unit's strings: one readonly pool at lbl_80367BA4 (0x74 bytes, shared with fn_800F3360.c/fn_800F35AC.cpp),
   reached through the label with the offset, the string in a comment */
extern "C" char lbl_80367BA4[];

extern "C" {
extern CData* fn_800F0AF4(int);
extern CData* fn_800F0B04(const char*);
extern char* fn_800F416C(MapUnit*);
extern void* fn_8012759C(MapUnit*);
extern int fn_800F002C(void*, int);

static inline CData* Data(MapUnit* m) {
    char* s;
    CData* r;
    if (m->unkDA >= 0) {
        return fn_800F0AF4(m->unkDA);
    }
    s = fn_800F416C(m);
    if (s == 0 || *s == 0) {
        return fn_800F0B04(lbl_80367BA4 + 0x11 /* "AID_DUMMY" */);
    }
    r = fn_800F0B04(s);
    if (r == 0) {
        r = fn_800F0B04(lbl_80367BA4 + 0x11 /* "AID_DUMMY" */);
    }
    return r;
}
typedef struct S10 { u8 pad[0x15]; u8 b15; } S10;
extern f32 fn_8001EBC8(int, f32, f32, f32, f32);
#define WRAP360(a) ((a) - (int)((a) / 360.0f) * 360)
static inline f32 Angle(MapUnit* m) { return 0.015625f * m->angle; }
static inline u16 Speed(MapUnit* m) { return Data(m)->v10->b15 * 10; }
static inline f32 Fabs(f32 x) { double y = __fabs(x); return (f32)y; }
int fn_800FC09C(MapUnit* m, f32 s) {
    int sp = Speed(m);
    f32 a = WRAP360(Angle(m));
    f32 b = WRAP360(s);
    int x = Fabs(b - a);
    if (x > 0xB4) x = 0x168 - x;
    int v = fn_8001EBC8(2, 0.0f, sp, 180.0f, x);
    int r = v / 16.666666f;
    if (r < 4) r = 4;
    return r;
}
}
