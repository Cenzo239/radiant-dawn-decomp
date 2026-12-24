/* fn_80167F5C: AI: priority of a unit in the turn order (names guessed): never negative; threat and movement count against
 * it, the skills and items that let it act first count for it, and b117 and the byte at 0x3A8 come before all that.
 * Shape: the y argument of fn_801676D8 is a local with a cast self-copy, which swaps the two argument loads (y first, into
 * r0). The literal 0 bound to the reference parameter of Max is an object of its own, lbl_804CA7B0 (.sdata). */
#include "game/rQ_80163178/common.h"

extern "C" {
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
FE10_PROTO extern void *lbl_804CA5C4;
FE10_PROTO int fn_8011B77C(void*, p32arg);
#else
extern u32 lbl_804CA5C0; /* "SID_STEAL" */
extern u32 lbl_804CA5C4; /* "SID_GALLDRER" */
int fn_8011B77C(void*, u32);
#endif
s8 fn_8012408C(Unit*);     /* movement */
u16 fn_801676D8(int, int); /* threat value of a tile */
Unit* fn_80127CA0(Unit*);
u32 fn_80167E94(Unit* u);
}

template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }

extern "C" int fn_80167F5C(Unit* u) {
    s8 yy = u->y;
    yy = (s8)(int)yy;
    int d = fn_801676D8(u->x, yy) >> 4;
    int s;
    s8 v = fn_8012408C(u);
    s = -(v + d);
    if (fn_8011B77C(u->skills, lbl_804CA5C4)) {
        s += 0x78;
    } else if (fn_8011B77C(u->skills, lbl_804CA5C0)) {
        s += 0x50;
    } else {
        s += fn_80167E94(u);
    }
    if (u->b117) {
        s += u->b117 << 16;
        if (u == fn_80127CA0(u)) {
            s -= 0x4000;
        }
        s += (((s8*)u)[0x3A8] + 0x80) << 8;
    } else {
        s += (((s8*)u)[0x3A8] + 0x80) << 16;
    }
    return Max(s, 0);
}
