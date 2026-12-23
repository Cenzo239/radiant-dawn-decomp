/* fn_8012152C: find the cheapest free tile near (*ox, *oy) for a unit and write it back
 * (proposed name: findNearestFreeTile).
 * The unit is lifted off the map while the movement grid is rebuilt from (*ox, *oy) with the move costs of the
 * pegasus knight class, and put back at the end. */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {
extern Map lbl_803EC898;
extern void* fn_8010B200(void*);
extern void fn_80114888(Map*, int);
extern void fn_801151BC(Map*, Unit*);
extern void fn_8011540C(Map*, void*);
extern void fn_8011567C(Map*, void*);
extern void fn_80115764(Map*, s8, s8, u16);
extern s16 fn_80115CD8(Map*, s8, s8);
extern int fn_801658E4(Unit*, s8, s8);

static inline s8 posX(Unit* u) { return u->x; }
static inline s8 posY(Unit* u) { return u->y; }
static inline int tile(s8 x, s8 y) { return x + y * 0x40; }

/* Clear the unit's tile and return what was there. */
static inline u8 liftUnit(Unit* u) {
    u8 old = lbl_803EC898.ter[0][tile(posX(u), posY(u))];
    lbl_803EC898.ter[0][tile(posX(u), posY(u))] = 0;
    return old;
}

/* The TU's string pool is .rodata, lbl_80369010; its first seven strings belong to earlier functions
   (the TU generator drops this helper). */
#pragma pool_strings on
#pragma readonly_strings on
const char* pool_12152c(int i) {
    return i == 0 ? "PID_SOTHE" : i == 1 ? "gf_gameover" : i == 2 ? "NOBTL_" : i == 3 ? "FE10PersonGrowth" :
           i == 4 ? "PID_RIEUSION" : i == 5 ? "PID_LEARNE" : "PID_RAFIEL";
}

#if !TARGET_PC
/* Pool end: "FE10JobGrowth" (+0x63) follows this function's string, but no function of the DOL uses
   it: a later function that the link dropped must have made it (probably the class counterpart of
   fn_8011F9C4). This dead helper (force_active off, dead-stripped; declared, so the TU generator
   keeps it) makes both in order. */
void fe10_pool_order_8012152C(const char** s);
#pragma push
#pragma force_active off
void fe10_pool_order_8012152C(const char** s) {
    s[0] = "JID_PEGASUSKNIGHT";
    s[1] = "FE10JobGrowth";
}
#pragma pop
#endif

void fn_8012152C(Unit* u, s8* ox, s8* oy) {
    u8 keep;
    u16 best;
    int y;

    keep = liftUnit(u);
    fn_80114888(&lbl_803EC898, 6);
    fn_8011567C(&lbl_803EC898, 0);
    fn_8011540C(&lbl_803EC898, fn_8010B200((void*)"JID_PEGASUSKNIGHT"));
    fn_80115764(&lbl_803EC898, *ox, *oy, 0x40);
    fn_801151BC(&lbl_803EC898, u);
    best = 9999;
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        int x;
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (((s16*)lbl_803EC898.cur)[(s8)x + (s8)y * 0x40] >= 0) {
                Map* q = (Map*)((u8*)&lbl_803EC898 + (s8)y * 0x40 + (s8)x);
                if (*(s8*)q->g5 == 0 && fn_801658E4(u, x, y) == 0 && q->ter[0][0] == 0) {
                    if (fn_80115CD8(&lbl_803EC898, x, y) <= 30000) {
                        s16 c = ((s16*)lbl_803EC898.cur)[(s8)x + (s8)y * 0x40];
                        if (best > (u16)c) {
                            *ox = x;
                            best = c;
                            *oy = y;
                        }
                    }
                }
            }
        }
    }
    lbl_803EC898.ter[0][u->x + u->y * 0x40] = keep;
}
}
