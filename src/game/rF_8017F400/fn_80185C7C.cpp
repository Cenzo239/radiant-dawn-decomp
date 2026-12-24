/* The moving background of the menus: its two kinds, "window/back.cms" and "window/back2.cms". */
#include "game/rF_8017F400/u_8018574C.h"

#pragma auto_inline off

extern "C" {

extern void fn_80185A10(void* parent, int mode);

void fn_80185C7C(void* p)
{
    fn_80185A10(p, 0);
}

void fn_80185C84(void* p)
{
    fn_80185A10(p, 1);
}

}
