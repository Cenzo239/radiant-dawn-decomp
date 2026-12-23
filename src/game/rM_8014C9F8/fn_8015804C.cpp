/* AI: score of a map tile for a unit: half the terrain bonus, plus the units around it, minus the
   danger value of the tile (fn_801676D8). Proposed name: AiTileScore.
   The other AI files call fn_8015814C, fn_80158208 and fn_801676D8 in this order with the same
   arguments; here fn_8015814C (next function in the same unit) is inlined.
   Key: its result is an accumulator that starts at 0 (`int r = 0; r += ...;`). With
   `int r = ... >> 1;` the shift moves behind the fn_80158208 call or shares the sum's register. */
#include "game/rM_8014C9F8/ai.h"

extern "C" {

extern u8* fn_801181E8(Map*, int, int);
extern int fn_8011B77C(void*, void*);
extern char* lbl_804CA500;
extern int fn_80158208(Unit*, int, int, int);
extern u16 fn_801676D8(int, int);

static inline int Terrain(Unit* u, u8* t) {
    int a;
    if (fn_8011B77C((u8*)u + 0x12C, lbl_804CA500)) {
        s8* s = *(s8**)(t + 8);
        a = s[3] + s[4];
        a += s[5];
        a += (u8)s[6];
    } else {
        s8* s = *(s8**)(t + 8);
        a = s[0] + s[1];
        a += s[2];
        a += (u8)s[6];
    }
    return a;
}

/* fn_8015814C; the last argument is unused, every caller passes 0. */
static inline int fn_8015814C_i(Unit* u, int x, int y, int unused) {
    int r = 0;
    u8* t = fn_801181E8(&lbl_803EC898, (s8)x, (s8)y);
    r += Terrain(u, t) >> 1;
    return r;
}

#pragma use_lmw_stmw off
int fn_8015804C(Unit* u, int x, int y) {
    int r = 0;
    r += fn_8015814C_i(u, x, y, 0);
    r += fn_80158208(u, x, y, 0);
    r -= fn_801676D8((s8)x, (s8)y) >> 4;
    return r;
}

}
