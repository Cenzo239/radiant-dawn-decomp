/* fn_8002E738: makes one side of a battle an object of the map, for example a door: a unit with a person and a class of
   its own. fn_80026EE8 calls it for the defender. Exact.

   The two records are static objects of the function in the original, each behind a guard. They are defined here because
   this file feeds no other link unit (fn_8002E1C4.c, with the functions around this one, feeds sixteen). */
#include "game/rB_8002E1C4/types.h"
#include "game/rT_80026898/u_80026898.h"

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern s8 lbl_804CB178;
extern s8 lbl_804CB179;
extern PersonData lbl_803CA4C8;
extern JobData lbl_803CA5C4;
FE10_PROTO extern Force* lbl_804CB814;
#else
/* ---- .sbss 0x804CB178-0x804CB180: guards of the two records, 1 = constructed */
s8 lbl_804CB178;
s8 lbl_804CB179;

/* ---- .bss 0x803CA4C8-0x803CA6E0 */
PersonData lbl_803CA4C8;
JobData lbl_803CA5C4;

extern Force* lbl_804CB814;
#endif

void fn_80118D24(PersonData* p); /* constructors */
void fn_80118DF4(JobData* p);
void fn_800F3900(void);

void fn_8002E738(BattleUnit* p)
{
    if (!lbl_804CB178) {
        fn_80118D24(&lbl_803CA4C8);
        lbl_804CB178 = 1;
    }
    if (!lbl_804CB179) {
        fn_80118DF4(&lbl_803CA5C4);
        lbl_804CB179 = 1;
    }
    lbl_803CA5C4.traits |= 0x1000; /* SFXC_DOORBREAK */
    lbl_803CA5C4.max[0] = 100;     /* HP */
    fn_800F3900();
    p->u.job = &lbl_803CA5C4;
    p->u.person = &lbl_803CA4C8;
    p->u.force = lbl_804CB814;
}
}
