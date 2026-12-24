/* fn_801A3FF8: draws the unit's model of fn_801A6220 with an alpha test (its callback for fn_80080910). */
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

extern void fn_800217CC(int x);
extern void fn_80021808(int a, int b, int c, int d, int e);
extern void fn_8001A4DC(void* p);

void fn_801A3FF8(void* p)
{
    fn_800217CC(0);
    fn_80021808(6, 0x80, 1, 0, 0);
    fn_8001A4DC(p);
    fn_800217CC(1);
    fn_80021808(7, 0, 1, 7, 0);
}

}
